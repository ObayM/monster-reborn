#include "../types/direct_input.h"

/* Unregisters the message handler, then unacquires and releases the device */
GAME_FN(0x4a6810, THISCALL, uint32_t, DirectKeyboard_Close, (DirectKeyboard *self)) {
    CALL(WindowHandlers_RemoveForCurrentThread, self ? (uint32_t)&self->message_vtbl : 0);
    uint32_t *device = (uint32_t *)self->device;
    if (device) {
        CALL_STD(((uint32_t *)*device)[0x20 / 4], device);
        device = (uint32_t *)self->device;
        if (device) {
            CALL_STD(((uint32_t *)*device)[0x8 / 4], device);
            self->device = 0;
        }
    }
    return 0;
}
