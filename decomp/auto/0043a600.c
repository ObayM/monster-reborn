#include "../decomp.h"

/* scalar deleting destructor: run the destructor, and free the object when the delete flag is set */
GAME_FN(0x43a600, THISCALL, uint32_t, ScalarDeletingDtor_43a600, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x43a620, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
