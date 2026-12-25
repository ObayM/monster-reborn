#include "../types/direct_input.h"

/* Creates the keyboard device through the global DirectInput, sets data format and cooperative level, and acquires it.
 * Returns 0 on success, or 7, 8 or 9 for the failing step. */
GAME_FN(0x4a6720, THISCALL, uint32_t, DirectKeyboard_Open, (DirectKeyboard *self)) {
    CALL(DirectKeyboard_Close, self);
    self->keys.current = 0;
    uint32_t *down = (uint32_t *)self->keys.down;
    for (uint32_t i = 0; i < 0x80; i++) down[i] = 0;

    uint32_t *device_slot = &self->device;
    DirectInput *input = (DirectInput *)(uintptr_t)DirectInput_Object;
    uint32_t *com = (uint32_t *)input->version3;
    if (CALL_STD(((uint32_t *)*com)[3], com, ADDR(Input_GuidSysKeyboard), device_slot, 0) != 0) return 7;

    uint32_t *device = (uint32_t *)*device_slot;
    if (CALL_STD(((uint32_t *)*device)[0x2c / 4], device, ADDR(Data_DIKbDataFormat)) != 0) {
        device = (uint32_t *)*device_slot;
        if (device) {
            CALL_STD(((uint32_t *)*device)[2], device);
            *device_slot = 0;
        }
        return 8;
    }

    uint32_t set_coop = ((uint32_t *)*(uint32_t *)*device_slot)[0x34 / 4];
    uint32_t window = CALL_STD(AT_WinApp_GetCurrentWindow, 6);
    if (CALL_STD(set_coop, *device_slot, window) != 0) {
        device = (uint32_t *)*device_slot;
        if (device) {
            CALL_STD(((uint32_t *)*device)[2], device);
            *device_slot = 0;
        }
        return 9;
    }

    self->acquired = 0;
    CALL(WindowHandlers_AddForCurrentThread, self ? (uint32_t)&self->message_vtbl : 0);
    if (self->acquired == 0) {
        device = (uint32_t *)self->device;
        if (CALL_STD(((uint32_t *)*device)[0x1c / 4], device) != 0) {
            self->acquired = 0;
            return 0;
        }
    }
    self->acquired = 1;
    return 0;
}
