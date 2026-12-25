#include "../decomp.h"

GAME_FN(0x5be050, CDECLCALL, int32_t, Half_RoundUp, (int32_t x)) {
    int32_t doubled = (int32_t)((uint32_t)x * 5u + 5u);
    return doubled / 10;
}
