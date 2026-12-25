#include "../decomp.h"

/* calls helper with two args, then reports flags from bytes at +4 and +5 as a bitmask */
GAME_FN(0x54af60, THISCALL, uint32_t, Mouse_Read, (uint8_t *self, uint32_t a, uint32_t b, int32_t *out)) {
    CALL(Mouse_GetClientPos, self, a, b);
    *out = 0;
    if (self[4] != 0) {
        *out = 1;
    }
    if (self[5] != 0) {
        *out = *out + 2;
    }
    return 0;
}
