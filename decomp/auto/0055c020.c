#include "../decomp.h"

/* resets a holder: frees the old object if one was held, then allocates 0x100 bytes and fills them with noise */
GAME_FN(0x55c020, THISCALL, void, WipeNoise_Create, (uint8_t *holder)) {
    uint8_t had = FIELD(uint8_t, holder, 0);
    FIELD(uint8_t, holder, 0) = 0;
    if (had != 0) {
        uint32_t old = FIELD(uint32_t, holder, 4);
        FIELD(uint32_t, holder, 4) = 0;
        CALL(Mem_Free, old);
    } else {
        FIELD(uint32_t, holder, 4) = 0;
    }
    uint32_t mem = CALL(Mem_Alloc, 0x100);
    if (mem != 0) {
        FIELD(uint32_t, holder, 4) = CALL(Wipe_FillNoise, mem);
        FIELD(uint8_t, holder, 0) = 1;
        return;
    }
    FIELD(uint8_t, holder, 0) = 1;
    FIELD(uint32_t, holder, 4) = 0;
}
