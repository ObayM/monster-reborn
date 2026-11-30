#include "../decomp.h"

/* scans 5 slots of a player's table, calls a per-slot query, returns the max of the selected result fields (-1 if none) */
GAME_FN(0x5affd0, CDECLCALL, int32_t, sub_5affd0_5affd0, (uint32_t p1, uint32_t p2, int32_t p3, uint32_t unused4, int32_t p5, uint32_t unused6, int32_t p7)) {
    int32_t out[3];
    int32_t best = -1;
    int32_t i = 0;
    uint32_t off = 0;
    do {
        if (i != p3 &&
            (GAME_VAR(uint32_t, 0xa55d74 + (p2 & 1) * 0xd44 + off) & 0xfff) != 0) {
            int32_t v = 0;
            if (p1 == p2) {
                CALL_CDECL(0x5add60, p2, (uint32_t)i, (uint32_t)out);
            } else {
                CALL_CDECL(0x5addc0, p2, (uint32_t)i, (uint32_t)out);
            }
            if (p7 != 0 && out[1] >= 0) {
                v = out[1];
            }
            if (p5 != 0 && !(v > out[2])) {
                v = out[2];
            }
            if (v > best) {
                best = v;
            }
        }
        off += 0x90;
        i++;
    } while ((int32_t)off < 0x2d0);
    return best;
}
