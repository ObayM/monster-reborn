#include "../types/pad.h"

typedef struct JoyPollInfo {
    uint32_t wXpos;    /* 0x00 */
    uint32_t wYpos;    /* 0x04 */
    uint32_t wZpos;    /* 0x08 */
    uint32_t wButtons; /* 0x0c */
} JoyPollInfo;
_Static_assert(offsetof(JoyPollInfo, wYpos) == 4 && offsetof(JoyPollInfo, wXpos) == 0 &&
               offsetof(JoyPollInfo, wButtons) == 0x0c && sizeof(JoyPollInfo) == 0x10,
               "JoyPollInfo");

typedef struct JoyPollInfoEx {
    uint32_t dwSize;         /* 0x00 */
    uint32_t dwFlags;        /* 0x04 */
    uint32_t dwXpos;         /* 0x08 */
    uint32_t dwYpos;         /* 0x0c */
    uint32_t dwZpos;         /* 0x10 */
    uint32_t dwRpos;         /* 0x14 */
    uint32_t dwUpos;         /* 0x18 */
    uint32_t dwVpos;         /* 0x1c */
    uint32_t dwButtons;      /* 0x20 */
    uint32_t dwButtonNumber; /* 0x24 */
    uint32_t dwPOV;          /* 0x28 */
    uint32_t dwReserved1;    /* 0x2c */
    uint32_t dwReserved2;    /* 0x30 */
} JoyPollInfoEx;
_Static_assert(offsetof(JoyPollInfoEx, dwSize) == 0 &&
               offsetof(JoyPollInfoEx, dwFlags) == 4 &&
               offsetof(JoyPollInfoEx, dwXpos) == 8 &&
               offsetof(JoyPollInfoEx, dwYpos) == 0x0c &&
               offsetof(JoyPollInfoEx, dwButtons) == 0x20 &&
               sizeof(JoyPollInfoEx) == 0x34,
               "JoyPollInfoEx");

/* Polls the configured joystick and records its directional/button state into the active input slot */
GAME_FN(0x547e60, THISCALL, uint32_t, Joystick_Poll, (Joystick *self)) {
    if (self->ready == 0) {
        return 1;
    }

    self->buttons.current = 1u - self->buttons.current;

    Buttons *buttons = &self->buttons;
    uint32_t x, y, button_bits;

    if ((int32_t)self->button_count <= 4) {
        JoyPollInfo info = {0};

        if (WIN32(joyGetPos, self->joy_id, &info) != 0) {
            return 2;
        }

        y = info.wYpos & 0xffffu;
        x = info.wXpos & 0xffffu;
        button_bits = info.wButtons & 0xffffu;
    } else {
        JoyPollInfoEx info_ex = {0};
        info_ex.dwSize = 0x34;
        info_ex.dwFlags = 0xff;

        if (WIN32(joyGetPosEx, self->joy_id, &info_ex) != 0) {
            return 2;
        }

        y = info_ex.dwYpos & 0xffffu;
        x = info_ex.dwXpos & 0xffffu;
        button_bits = info_ex.dwButtons;
    }

    buttons->down[buttons->current][0] = (uint8_t)(y < self->up_below);
    buttons->down[buttons->current][1] = (uint8_t)(y > self->down_above);
    buttons->down[buttons->current][2] = (uint8_t)(x < self->left_below);
    buttons->down[buttons->current][3] = (uint8_t)(x > self->right_above);

    for (int32_t i = 0; i < (int32_t)self->button_count; i++) {
        buttons->down[buttons->current][4 + i] = (uint8_t)(button_bits & 1u);
        button_bits >>= 1;
    }

    return 0;
}
