#include "../decomp.h"

/* calls a base initializer, optionally frees the object, and returns it */
GAME_FN(0x449570, THISCALL, void *, Object_InitAndMaybeFree_449570, (void *self, uint32_t flags)) {
    CALL_THIS(0x449590, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
