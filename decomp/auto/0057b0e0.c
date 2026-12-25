#include "../decomp.h"

/* Checks a side/index-specific condition and returns whether a flag bit is set. */
GAME_FN(0x57b0e0, CDECLCALL, uint32_t, sub_57b0e0, (uint8_t *param_1, uint32_t param_2)) {
    uint32_t side = param_2 & 0xffu;
    uint32_t index = (param_2 >> 8) & 0xffu;
    uint32_t byte_offset;
    uint32_t result;

    if (index >= 5u)
        return 0;

    if ((uint32_t)(param_1[2] & 1u) == side)
        return 0;

    byte_offset = (side & 1u) * 3396u + index * 144u;

    if ((FIELD(uint32_t, (void *)Place_Card, byte_offset) & 0xfffu) == 0)
        return 0;

    result = CALL(Place_CanBeTargeted, side, index);
    if (result == 0)
        return 0;

    if ((uint16_t)param_2 == FIELD(uint16_t, param_1, 0x10))
        return 0;

    return ((uint32_t)FIELD(uint8_t, (void *)Place_Flags, byte_offset) >> 1) & 1u;
}
