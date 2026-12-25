#include "../types/display.h"

/* scalar deleting destructor: run the destructor, then free the object if the delete flag is set */
GAME_FN(0x4a87e0, THISCALL, uint32_t, Display_Delete, (Display *self, uint32_t flags)) {
    CALL(Display_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)(uintptr_t)self;
}
