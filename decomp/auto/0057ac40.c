#include "../decomp.h"

/* tests a table flag and returns an inverted status bit */
GAME_FN(0x57ac40, CDECLCALL, uint32_t, sub_57ac40, (uint32_t param_1, uint32_t param_2)) {
    uint32_t v = (param_2 >> 8) & 0xffu;
    if (v < 5u || v > 10u) {
        return 0;
    }

    uint32_t idx = v * 144u + (param_2 & 1u) * 3396u;
    uint8_t *base = (uint8_t *)&GAME_VAR(uint32_t, Place_Card);

    if ((FIELD(uint32_t, base, idx) & 0xfffu) == 0) {
        return 0;
    }

    uint32_t b = (~(uint32_t)base[idx + 6]) & 0xffu;
    return (b >> 1) & 1u;
}
