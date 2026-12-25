#include "../decomp.h"

/* Calls a base initializer, then conditionally frees this; returns this. */
GAME_FN(0x456680, THISCALL, uint32_t, LinkEffect_Delete, (uint32_t self, uint32_t flags)) {
    CALL(LinkEffect_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
