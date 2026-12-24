#include "../decomp.h"

/* scalar deleting destructor: runs the class destructor, then frees the object if flag bit 0 is set */
GAME_FN(0x44d820, THISCALL, uint32_t, Class_DeletingDtor_44d820, (void *self, uint32_t flags)) {
    CALL_THIS(0x44cf40, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
