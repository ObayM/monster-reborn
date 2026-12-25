#include "../decomp.h"

/* initializes a base subobject, then conditionally frees the object */
GAME_FN(0x40eb10, THISCALL, uint32_t, SharedRef_DeleteImage, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_DestructImage, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
