#include "../decomp.h"

/* computes (param * 5 + 4) / 10 with signed 32-bit arithmetic */
GAME_FN(0x5be070, CDECLCALL, int32_t, ScaledParam_5be070, (int32_t param)) {
    int32_t value = (int32_t)((uint32_t)param * 5u + 4u);
    return value / 10;
}
