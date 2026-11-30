#include "../decomp.h"

/* counts slots 5..(10 or 11) of a player's table (player = param1&1) that are occupied and match flag-bit filters */
GAME_FN(0x56a320, CDECLCALL, uint32_t, sub_56a320_56a320, (uint32_t player, int32_t a, int32_t b, int32_t extra)) {
    uint32_t count = 0;
    int32_t limit = (extra != 0) + 10;
    uint32_t i = 5;
    uint32_t base = (player & 1) * 0xd44;
    if (limit > 5) {
        uint32_t idx = i;
        for (;;) {
            uint32_t off = idx * 0x90 + base;
            if ((GAME_VAR(uint32_t, 0xa55d74 + off) & 0xfff) != 0) {
                uint32_t bit = GAME_VAR(uint8_t, 0xa55d7a + off) & 2;
                int inc;
                if (a == 0) {
                    if (b == 0) inc = 1;
                    else inc = (bit == 0);
                } else {
                    if (b != 0) inc = 1;
                    else inc = (bit != 0);
                }
                if (inc) count++;
            }
            i++;
            idx = i & 0xffff;
            if (!((int32_t)idx < limit)) break;
        }
    }
    return count & 0xffff;
}
