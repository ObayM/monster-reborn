#include "../decomp.h"

/* resets a holder: frees old object (via Mem_Free), allocates 0x100 bytes and constructs into it */
GAME_FN(0x55c020, THISCALL, void, WipeNoise_Create, (uint8_t *self)) {
    uint8_t flag = FIELD(uint8_t, self, 0);
    FIELD(uint8_t, self, 0) = 0;
    if (flag != 0) {
        uint32_t old = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, self, 4) = 0;
        CALL(Mem_Free, old);
    } else {
        FIELD(uint32_t, self, 4) = 0;
    }
    uint32_t mem = CALL(Mem_Alloc, 0x100);
    if (mem != 0) {
        uint32_t obj = CALL(Wipe_FillNoise, mem);
        FIELD(uint32_t, self, 4) = obj;
        FIELD(uint8_t, self, 0) = 1;
        return;
    }
    FIELD(uint8_t, self, 0) = 1;
    FIELD(uint32_t, self, 4) = 0;
}
