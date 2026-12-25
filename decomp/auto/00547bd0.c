#include "../types/pad.h"

/* scalar deleting destructor: runs the destructor, then frees the object if bit 0 of flags is set */
GAME_FN(0x547bd0, THISCALL, uint32_t, Joystick_Delete, (Joystick *self, uint32_t flags)) {
    CALL(Joystick_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
