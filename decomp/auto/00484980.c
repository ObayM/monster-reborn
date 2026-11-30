#include "../decomp.h"

/* scalar deleting destructor: calls destructor at 0x485020 and frees self if bit 0 is set */
GAME_FN(0x484980, THISCALL, void *, DeletingDtor_484980, (void *self, uint32_t flags)) {
    CALL_THIS(0x485020, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
