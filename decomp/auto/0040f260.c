#include "../decomp.h"

/* scalar deleting destructor: resets the vtable, optionally frees the object, returns this */
GAME_FN(0x40f260, THISCALL, void *, Object_ScalarDtor, (void *self, uint32_t flags)) {
    CALL(Object_SetVtbl_40f280, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
