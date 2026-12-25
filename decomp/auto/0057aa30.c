#include "../decomp.h"

/* Checks a per-entity/state table and returns a derived flag */
GAME_FN(0x57aa30, CDECLCALL, uint32_t, sub_57aa30, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t low = param_2 & 0xffu;
    if (low == (param_1[2] & 1u)) {
        return 0;
    }

    uint32_t index = ((param_2 >> 8) & 0xffu) * 0x90u
                   + (low & 1u) * 0xd44u;

    uint32_t *table = (uint32_t *)((uint8_t *)&GAME_VAR(uint32_t, Place_Card) + index);
    if ((*table & 0xfffu) == 0) {
        return 0;
    }

    uint32_t value = *(uint8_t *)((uint8_t *)&GAME_VAR(uint8_t, Place_Flags) + index);
    value = (~value) & 0xffu;
    return (value >> 1) & 1u;
}
