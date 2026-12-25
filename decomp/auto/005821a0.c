#include "../decomp.h"

GAME_FN(0x5821a0, CDECLCALL, uint32_t, sub_5821a0, (uint8_t *param)) {
    uint32_t idx = param[2] & 1;

    if ((FIELD(uint32_t, (void *)0xa56430, idx * 0xd44u) & 0x10000u) != 0) {
        return 0;
    }

    if ((int32_t)CALL(CountActiveSlots_56a000, idx) < 4) {
        return 0;
    }

    return CALL(sub_570b40, param[2] & 1) != 0;
}
