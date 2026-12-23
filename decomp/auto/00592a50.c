#include "../decomp.h"

/* Writes a 16-bit value into the slot selected by the top 3 bits of word +4, then advances that selector. */
GAME_FN(0x592a50, CDECLCALL, void, sub_592a50, (uint8_t *param_1, uint32_t param_2)) {
    if (param_1 != NULL) {
        uint32_t index = (uint32_t)FIELD(uint16_t, param_1, 4) >> 13;
        FIELD(uint16_t, param_1, 6 + index * 2) = (uint16_t)param_2;

        uint32_t old = FIELD(uint16_t, param_1, 4);
        uint32_t low = old & 0x1fff;
        uint32_t high = old & 0xe000;
        high = (high + 0x2000) ^ low;
        FIELD(uint16_t, param_1, 4) = (uint16_t)high;
    }
}
