#include "../decomp.h"

GAME_FN(0x5be070, CDECLCALL, int32_t, Half_RoundDown, (int32_t param)) {
    int32_t value = (int32_t)((uint32_t)param * 5u + 4u);
    return value / 10;
}
