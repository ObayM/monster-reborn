#include "../decomp.h"

/* scalar deleting destructor: destructs object and optionally frees memory */
GAME_FN(0x4188d0, THISCALL, void *, DeletingDestructor_4188d0, (void *self, uint32_t flags)) {
    CALL_THIS(0x4188f0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
