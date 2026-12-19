// Performance figures, see perf_ios.h. iOS has no public GPU load counter: KosmicKrisp passes on the GPU start and end
// time Metal reports for every commit (doom_record_gpu, which the driver looks up in the executable), and the load is
// the part of the time covered by at least one of them. It counts the game's own work only. There is no public
// temperature either, only NSProcessInfo.thermalState (read by the callers).
#include "perf_ios.h"
#include <TargetConditionals.h>
#include <mach/mach.h>
#include <os/lock.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <time.h>
#include <unistd.h>
#if TARGET_OS_IPHONE
#include <os/proc.h>
#endif

static double now_s(void) { return (double)clock_gettime_nsec_np(CLOCK_UPTIME_RAW) / 1e9; }   // Metal's time base

// ---------------- GPU ----------------
struct span { double t0, t1; };
enum { NSPAN = 16384 };                    // several seconds of commits
static struct span spans[NSPAN];
static uint64_t nspans;
static os_unfair_lock spans_lock = OS_UNFAIR_LOCK_INIT;
__attribute__((visibility("default"), used)) void doom_record_gpu(double t0, double t1);
void doom_record_gpu(double t0, double t1) {   // on Metal's callback threads, in any order
    if (!(t0 > 0) || !(t1 >= t0)) return;
    os_unfair_lock_lock(&spans_lock);
    spans[nspans++ % NSPAN] = (struct span){ t0, t1 };
    os_unfair_lock_unlock(&spans_lock);
}
static int by_start(const void *a, const void *b) {
    double x = ((const struct span *)a)->t0, y = ((const struct span *)b)->t0;
    return (x > y) - (x < y);
}
double rt_perf_gpu(double seconds) {
    // ends a quarter of a second ago: a commit is only reported once it has finished
    double to = now_s() - 0.25, from = to - seconds;
    struct span *s = malloc(sizeof spans);
    if (!s) return -1;
    os_unfair_lock_lock(&spans_lock);
    uint64_t have = nspans < NSPAN ? nspans : NSPAN, n = 0;
    for (uint64_t i = 0; i < have; i++) if (spans[i].t1 > from && spans[i].t0 < to) s[n++] = spans[i];
    os_unfair_lock_unlock(&spans_lock);
    qsort(s, n, sizeof *s, by_start);
    double busy = 0, end = from;
    for (uint64_t i = 0; i < n; i++) {     // commits overlap: count the time they cover once
        double a = s[i].t0 > end ? s[i].t0 : end, b = s[i].t1 < to ? s[i].t1 : to;
        if (b > a) { busy += b - a; end = b; }
    }
    free(s);
    return have ? 100 * busy / seconds : -1;
}

// ---------------- frames ----------------
static _Atomic uint64_t presents, last_present, worst_gap;
void rt_perf_present(void) {
    uint64_t t = clock_gettime_nsec_np(CLOCK_UPTIME_RAW), last = atomic_exchange(&last_present, t);
    atomic_fetch_add(&presents, 1);
    uint64_t gap = last && t > last ? t - last : 0, w = atomic_load(&worst_gap);
    while (gap > w && !atomic_compare_exchange_weak(&worst_gap, &w, gap)) {}
}

// ---------------- CPU, memory ----------------
static _Atomic mach_port_t game_thread_port;
void rt_perf_game_thread(void) { atomic_store(&game_thread_port, mach_thread_self()); }   // keeps the port
static double thread_seconds(mach_port_t t) {
    thread_basic_info_data_t b; mach_msg_type_number_t c = THREAD_BASIC_INFO_COUNT;
    if (!t || thread_info(t, THREAD_BASIC_INFO, (thread_info_t)&b, &c)) return -1;
    return b.user_time.seconds + b.system_time.seconds + (b.user_time.microseconds + b.system_time.microseconds) / 1e6;
}
void rt_perf_sample(struct rt_perf *p) {
    static double t0, cpu0, game0 = -1; static uint64_t n0;
    double t = now_s(), dt = t - t0;
    struct rusage ru; getrusage(RUSAGE_SELF, &ru);
    double cpu = ru.ru_utime.tv_sec + ru.ru_stime.tv_sec + (ru.ru_utime.tv_usec + ru.ru_stime.tv_usec) / 1e6;
    double game = thread_seconds(atomic_load(&game_thread_port));
    uint64_t n = atomic_load(&presents), w = atomic_exchange(&worst_gap, 0), last = atomic_load(&last_present);
    uint64_t t_ns = clock_gettime_nsec_np(CLOCK_UPTIME_RAW), open = last && t_ns > last ? t_ns - last : 0;
    if (open > w) w = open;                // a freeze shows while it lasts
    int cores = (int)sysconf(_SC_NPROCESSORS_ONLN); if (cores < 1) cores = 1;
    *p = (struct rt_perf){ .cpu = -1, .game = -1, .gpu = rt_perf_gpu(1.0), .worst_ms = w / 1e6 };
    if (t0 > 0 && dt > 0) {
        p->fps = (n - n0) / dt;
        p->cpu = 100 * (cpu - cpu0) / (dt * cores);
        if (game >= 0 && game0 >= 0) p->game = 100 * (game - game0) / dt;
    }
    t0 = t; cpu0 = cpu; game0 = game; n0 = n;
    task_vm_info_data_t vm; mach_msg_type_number_t c = TASK_VM_INFO_COUNT;
    if (!task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&vm, &c)) {
        p->ram_gb = vm.phys_footprint / 1073741824.0;
#if TARGET_OS_IPHONE
        size_t left = os_proc_available_memory();
        if (left) p->limit_gb = (vm.phys_footprint + left) / 1073741824.0;
#endif
    }
}
