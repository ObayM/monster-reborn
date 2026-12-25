#include "../decomp.h"

GAME_FN(0x5a8040, CDECLCALL, uint32_t, Card_UpkeepCost, (uint32_t param)) {
    uint32_t v = param & 0xffff;
    if ((int32_t)v > 0x482) {
        if (v == 0x58c) return 1000;
        if (v == 0x590) return 500;
        return 0;
    }
    if (v == 0x482) return 700;
    if (v == 0x44b) return 2000;
    if (v == 0x46b) return 100;
    return 0;
}
