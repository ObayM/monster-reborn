#include "../decomp.h"

GAME_FN(0x5affd0, CDECLCALL, int32_t, Cpu_GetBestStat, (uint32_t p1, uint32_t p2, int32_t p3, int32_t p4, int32_t p5)) {
    int32_t out[3];
    int32_t best = -1;
    int32_t i = 0;
    uint32_t off = 0;
    do {
        if (i != p3 &&
            (GAME_VAR(uint32_t, ADDR(Place_Card) + (p2 & 1) * 0xd44 + off) & 0xfff) != 0) {
            int32_t v = 0;
            if (p1 == p2) {
                CALL(Monster_CalcStatsTurnedUp, p2, (uint32_t)i, (uint32_t)out);
            } else {
                CALL(Cpu_GuessStats, p2, (uint32_t)i, (uint32_t)out);
            }
            if (p4 != 0 && out[1] >= 0) {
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
