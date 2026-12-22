// On-screen gamepad (touch controls): the state the touch buttons and sticks set, read by gamepad.m as player 1.
#ifndef VPAD_IOS_H
#define VPAD_IOS_H
#include <stdint.h>

// XINPUT_GAMEPAD button bits (the Xbox layout gamepad.m reports)
enum {
    VPAD_UP = 0x0001, VPAD_DOWN = 0x0002, VPAD_LEFT = 0x0004, VPAD_RIGHT = 0x0008, VPAD_START = 0x0010, VPAD_BACK = 0x0020,
    VPAD_LTHUMB = 0x0040, VPAD_RTHUMB = 0x0080, VPAD_LSHOULDER = 0x0100, VPAD_RSHOULDER = 0x0200,
    VPAD_A = 0x1000, VPAD_B = 0x2000, VPAD_X = 0x4000, VPAD_Y = 0x8000,
};

// Button bits pressed on screen (OR of VPAD_*), and the two sticks and triggers as set by the touch controls.
void vpad_set_buttons(uint16_t buttons);
void vpad_set_left_stick(int16_t x, int16_t y);
void vpad_set_right_stick(int16_t x, int16_t y);
void vpad_set_triggers(uint8_t left, uint8_t right);
// 0 = Xbox labels, 1 = PS4 labels (cocoa_ios.m draws them; the game gets the same pad either way)
void vpad_set_layout(int layout);
int vpad_layout(void);

// Whether the touch pad is in use: gamepad.m reports it as connected for player 1 when no real pad is.
int vpad_active(void);
void vpad_set_active(int active);

// Copies the current state into the XINPUT_STATE bytes gamepad.m fills (wButtons, triggers, thumbsticks).
void vpad_read(uint16_t *buttons, uint8_t *lt, uint8_t *rt, int16_t ax[4]);
#endif
