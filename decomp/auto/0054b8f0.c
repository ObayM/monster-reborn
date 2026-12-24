#include "../decomp.h"

/* scalar deleting destructor: runs destruction and optionally frees the object */
GAME_FN(0x54b8f0, THISCALL, void *, ScalarDeletingDestructor_54b8f0, (void *self, uint32_t flags)) {
    CALL_THIS(0x54b910, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
