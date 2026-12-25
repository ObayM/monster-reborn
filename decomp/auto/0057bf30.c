#include "../decomp.h"

/* Validates a two-field selector against an object flag and a lookup table, returning a table bit. */
GAME_FN(0x57bf30, CDECLCALL, uint32_t, sub_57bf30, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t low = param_2 & 0xffu;
    uint32_t u = (param_2 >> 8) & 0xffu;
    uint32_t p;
    uint32_t offset;
    uint16_t v;

    if (low != 1u - (uint32_t)(param_1[2] & 1u)) {
        return 0;
    }
    if ((int32_t)u >= 5) {
        return 0;
    }

    p = low & 1u;
    offset = u * 0x90u + p * 0xd44u;

    v = *(const uint16_t *)(Place_Card + offset);
    if ((v & 0xfffu) == 0) {
        return 0;
    }

    v = *(const uint16_t *)(Place_Flags + offset);
    if ((v & 2u) != 0) {
        return 0;
    }

    return (uint32_t)(v & 1u);
}
