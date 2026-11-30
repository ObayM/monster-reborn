#include "../decomp.h"

/* frees the two LocalAlloc'd buffers at +0x28 and +0x2c and clears the pointers */
GAME_FN(0x546870, THISCALL, void, Buffers_Free_546870, (void *self)) {
    if (FIELD(uint32_t, self, 0x28) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da080), FIELD(uint32_t, self, 0x28));
        FIELD(uint32_t, self, 0x28) = 0;
    }
    if (FIELD(uint32_t, self, 0x2c) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da080), FIELD(uint32_t, self, 0x2c));
        FIELD(uint32_t, self, 0x2c) = 0;
    }
}
