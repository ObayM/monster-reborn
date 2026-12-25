#include "../decomp.h"

/* Checks a byte key against an object's flag and a word field after validating the key's fields. */
GAME_FN(0x57bd30, CDECLCALL, uint32_t, sub_57bd30, (uint32_t param_1, uint32_t param_2)) {
    uint32_t lo = param_2 & 0xff;
    uint32_t hi = (param_2 >> 8) & 0xff;

    if ((int32_t)hi >= 5) {
        return 0;
    }
    if ((*(uint8_t *)((uint8_t *)param_1 + 2) & 1) != lo) {
        return 0;
    }

    if (CALL(Place_CanBeTargeted, lo, hi) == 0) {
        return 0;
    }

    return (uint16_t)param_2 != *(uint16_t *)((uint8_t *)param_1 + 0x12) ? 1u : 0u;
}
