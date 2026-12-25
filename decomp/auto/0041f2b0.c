#include "../decomp.h"

/* Scalar deleting destructor: destroys the picture, then frees it when asked to */
GAME_FN(0x41f2b0, THISCALL, uint32_t, CardPicture_Delete, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x41f2d0, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
