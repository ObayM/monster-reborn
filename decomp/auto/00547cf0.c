#include "../types/pad.h"

/* Joystick init: probes device caps/position, stores axis thresholds, clears state block */
GAME_FN(0x547cf0, THISCALL, uint32_t, Joystick_Init, (Joystick *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *caps = (uint32_t *)(frame + 0x1c);
    uint32_t result;
    uint32_t xmin, xmax, ymin, ymax;

    self->ready = 0;
    if (self->device == PAD_DEVICE_NONE) {
        return 2;
    }
    if (WIN32(joyGetNumDevs) == 0) {
        return 1;
    }

    switch (self->device) {
    case 0:
        result = WIN32(joyGetDevCapsA, 0,
                       (uint32_t)(frame + 0x1c), 0x194);
        if (result != 0) goto fail;
        self->joy_id = 0;
        break;
    case 1:
        result = WIN32(joyGetDevCapsA, 1,
                       (uint32_t)(frame + 0x1c), 0x194);
        if (result != 0) goto fail;
        self->joy_id = 1;
        break;
    case 2:
        result = WIN32(joyGetDevCapsA, 0,
                       (uint32_t)(frame + 0x1c), 0x194);
        if (result == 0) {
            self->joy_id = 0;
        } else {
            result = WIN32(joyGetDevCapsA, 1,
                           (uint32_t)(frame + 0x1c), 0x194);
            if (result != 0) goto fail;
            self->joy_id = 1;
        }
        break;
    default:
        goto fail;
    }

    xmin = caps[9];
    xmax = caps[10];
    ymin = caps[11];
    ymax = caps[12];

    self->left_below = (xmax + xmin * 2) / 3;
    self->right_above = (xmin + xmax * 2) / 3;
    self->up_below = (ymax + ymin * 2) / 3;
    self->down_above = (ymin + ymax * 2) / 3;

    result = WIN32(joyGetPos, self->joy_id,
                   (uint32_t)(frame + 0xc));
    if (result != 0) {
        return 2;
    }

    self->ready = 1;
    for (uint32_t i = 0; i < 0x80; i++) {
        FIELD(uint32_t, self, 8 + i * 4) = 0;
    }
    return 0;

fail:
    self->device = PAD_DEVICE_NONE;
    return 2;
}
