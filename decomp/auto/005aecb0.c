#include "../decomp.h"

GAME_FN(0x5aecb0, CDECLCALL, uint32_t, Cpu_CanTribute, (uint32_t a, uint32_t b, uint32_t c, int32_t d)) {
    if (d != 0) {
        return CALL(Place_CanTributeForSummon, a, b, c);
    }
    return CALL(Place_CanTribute, a, b, c);
}
