#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x544090, THISCALL, void *, ScalarDeletingDestructor_544090, (void *self, uint32_t flags)) {
    CALL_THIS(0x543df0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
