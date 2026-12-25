#include "../types/pad.h"

/* Devices 0 to 2 are winmm joysticks, 3 to 18 DirectInput, 19 none. */
GAME_FN(0x547a20, THISCALL, int32_t, Pad_CreateDevice, (Pad *self)) {
    int32_t type = (int32_t)self->device;

    if (type == PAD_DEVICE_NONE) {
        return 2;
    }

    uint32_t obj;
    if (type >= 0 && type <= 2) {
        uint32_t mem = CALL(Mem_Alloc, 0x228);
        obj = mem ? CALL(Joystick_Construct, mem, self->device, self->button_count) : 0;
    } else if (type >= 3 && type <= 0x12) {
        uint32_t mem = CALL(Mem_Alloc, 0x4a4);
        obj = mem ? CALL(DirectPad_Construct, mem, self->device, self->button_count) : 0;
    } else {
        return 1;
    }

    uint8_t owns = self->owns;
    self->owns = 0;
    if (owns != 0) {
        Buttons *old = self->impl;
        self->impl = NULL;
        if (old != NULL) {
            VCALL(old, PAD_DEVICE_DELETE, 1);
        }
    } else {
        self->impl = NULL;
    }
    if (obj != 0) {
        self->impl = (Buttons *)obj;
        self->owns = 1;
    }
    uint32_t ready = VCALL(self->impl, PAD_IS_READY);
    return (ready & 0xff) ? 0 : 2;
}
