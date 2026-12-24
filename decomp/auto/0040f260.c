#include "../decomp.h"

/* scalar deleting destructor: resets the vtable, optionally frees the object, returns this */
GAME_FN(0x40f260, THISCALL, void *, Object_ScalarDtor_40f260, (void *self, uint32_t flags)) {
    CALL_THIS(0x40f280, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
