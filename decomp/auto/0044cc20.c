#include "../decomp.h"

/* scalar deleting destructor: destroys the object, then frees it if flags bit 0 is set */
GAME_FN(0x44cc20, THISCALL, uint32_t, Obj_Delete_44cc20, (uint32_t *self, uint32_t flags)) {
    CALL_THIS(0x41eed0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
