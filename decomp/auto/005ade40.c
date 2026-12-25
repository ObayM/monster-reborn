#include "../decomp.h"

GAME_FN(0x5ade40, CDECLCALL, int32_t, Cpu_GetBestAttack, (uint32_t side, int32_t skip)) {
    uint32_t buf[3];
    int32_t best = -1;
    int32_t i = 0;
    uint32_t off = 0;
    do {
        if (i != skip) {
            uint32_t v = GAME_VAR(uint32_t, ADDR(Place_Card) + (side & 1) * 0xd44 + off);
            if ((v & 0xfff) != 0) {
                if (CALL(Monster_MayAttack, side, i, 1) != 0) {
                    CALL(Cpu_GuessStats, side, i, buf);
                    if ((int32_t)buf[1] > best) {
                        best = (int32_t)buf[1];
                    }
                }
            }
        }
        off += 0x90;
        i++;
    } while ((int32_t)off <= 0x240);
    return best;
}
