// On-screen gamepad state (see vpad_ios.h). The touch controls write it on the main thread; the game polls it through
// gamepad.m on the guest thread, so every field is atomic.
#include "vpad_ios.h"
#include <stdatomic.h>
#include <string.h>

static _Atomic uint16_t g_buttons;
static _Atomic int16_t g_ax[4];          // left x, left y, right x, right y
static _Atomic uint8_t g_lt, g_rt;
static _Atomic int g_layout;
static _Atomic int g_active;

void vpad_set_buttons(uint16_t b) { atomic_store(&g_buttons, b); }
void vpad_set_left_stick(int16_t x, int16_t y) { atomic_store(&g_ax[0], x); atomic_store(&g_ax[1], y); }
void vpad_set_right_stick(int16_t x, int16_t y) { atomic_store(&g_ax[2], x); atomic_store(&g_ax[3], y); }
void vpad_set_triggers(uint8_t l, uint8_t r) { atomic_store(&g_lt, l); atomic_store(&g_rt, r); }
void vpad_set_layout(int layout) { atomic_store(&g_layout, layout); }
int vpad_layout(void) { return atomic_load(&g_layout); }
int vpad_active(void) { return atomic_load(&g_active); }
void vpad_set_active(int active) { atomic_store(&g_active, active); }

void vpad_read(uint16_t *buttons, uint8_t *lt, uint8_t *rt, int16_t ax[4]) {
    *buttons = atomic_load(&g_buttons);
    *lt = atomic_load(&g_lt);
    *rt = atomic_load(&g_rt);
    for (int i = 0; i < 4; i++) ax[i] = atomic_load(&g_ax[i]);
}
