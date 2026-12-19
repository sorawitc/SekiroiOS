// Live performance figures for the on-screen counter (cocoa_ios.m) and the [perf] log lines (boot_ios.m).
#pragma once
#include <stdint.h>
struct rt_perf {
    double fps, worst_ms;          // presents per second and the longest time between two since the last sample
    double cpu, game;              // percent of all cores, and of one core for the game's main thread (-1: not known)
    double gpu;                    // percent of the time the GPU was running the game's work (-1: not known)
    double ram_gb, limit_gb;       // what iOS counts against the app's memory limit, and that limit (0: not known)
};
void rt_perf_present(void);        // a frame was presented (vk_ios.c)
void rt_perf_game_thread(void);    // the calling thread is the game's main thread (boot_ios.m)
double rt_perf_gpu(double seconds);      // GPU busy percent over the last `seconds`
void rt_perf_sample(struct rt_perf *p);  // everything since the previous call; one caller only
