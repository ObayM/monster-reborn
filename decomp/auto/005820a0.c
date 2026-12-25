#include "../decomp.h"

/* returns 1 when the high byte of a table entry is >= its low byte minus param_3 (signed compare) */
GAME_FN(0x5820a0, CDECLCALL, uint32_t, sub_5820a0, (uint8_t *param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t idx = param_1[2] & 1u;
    uint16_t entry = FIELD(uint16_t, (void *)Player_HandCount, 3396u * idx);
    uint32_t diff = (uint32_t)(entry & 0xffu) - param_3;
    return ((int32_t)(entry >> 8) >= (int32_t)diff) ? 1u : 0u;
}
