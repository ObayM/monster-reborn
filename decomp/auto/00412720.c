#include "../decomp.h"

/* initializes the object, optionally frees it, and returns the object pointer */
GAME_FN(0x412720, THISCALL, uint32_t, sub_412720, (uint32_t self, uint32_t flags)) {
    CALL(SharedRef_Reset, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
