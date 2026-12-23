#include "../decomp.h"

/* scalar deleting destructor: destroys the object, then frees it when flags bit 0 is set */
GAME_FN(0x453060, THISCALL, uint32_t, ScalarDeletingDtor_453060, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x453080, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
