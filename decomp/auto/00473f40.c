#include "../decomp.h"

/* scalar deleting destructor: run destructor then conditionally free */
GAME_FN(0x473f40, THISCALL, uint32_t, ScalarDeletingDtor_473f40, (uint32_t self, uint32_t flags)) {
    CALL_THIS(0x473f60, (void *)self);
    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, (void *)self);
    }
    return self;
}
