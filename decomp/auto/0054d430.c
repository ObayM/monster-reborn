#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, then frees the object if the delete flag is set */
GAME_FN(0x54d430, THISCALL, uint32_t *, ScalarDeletingDtor_54d430, (uint32_t *self, int32_t flags)) {
    CALL_THIS(0x54d450, self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
