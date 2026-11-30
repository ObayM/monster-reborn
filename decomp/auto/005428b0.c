#include "../decomp.h"

/* frees the buffer at this+4 (if any) and clears the pointer; returns the free call's result, or 0 */
GAME_FN(0x5428b0, THISCALL, uint32_t, Buffer_Free_5428b0, (uint8_t *self)) {
    uint32_t r;
    if (FIELD(uint32_t, self, 4) != 0) {
        r = CALL_CDECL(0x5c52ba, FIELD(uint32_t, self, 4));
        FIELD(uint32_t, self, 4) = 0;
        return r;
    }
    return 0;
}
