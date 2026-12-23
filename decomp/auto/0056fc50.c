#include "../decomp.h"

/* Builds a 20-byte descriptor from a table entry and dispatches it to one of two handlers depending on a helper's result */
GAME_FN(0x56fc50, CDECLCALL, uint32_t, sub_56fc50, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint32_t local[5];
    uint32_t idx = param_2 * 0x24u + (param_1 & 1u) * 0x351u;
    uint32_t val = FIELD(uint32_t, (void *)0xa55d74, idx * 4u);

    FIELD(uint16_t, local, 0x00) = (uint16_t)(val & 0xfffu);
    FIELD(uint32_t, local, 0x06) = 0;
    FIELD(uint32_t, local, 0x02) = 0;
    FIELD(uint32_t, local, 0x0a) = 0;
    FIELD(uint32_t, local, 0x0e) = 0;
    FIELD(uint16_t, local, 0x12) = 0;

    uint32_t w2 = ((param_1 & 1u) & 0xffc1u) | ((param_2 & 0x1fu) << 1);
    FIELD(uint16_t, local, 0x02) = (uint16_t)w2;

    uint32_t f4 = ((((val >> 12) & 1u) + 2u * ((val >> 24) & 0x7fu)) << 5) & 0x1fe0u;
    FIELD(uint16_t, local, 0x04) = (uint16_t)(FIELD(uint16_t, local, 0x04) ^ (uint16_t)f4);

    uint32_t r = CALL_CDECL(0x56fbc0, param_1, param_2);
    uint32_t w = ((param_4 & 0xffu) << 8) | (param_3 & 0xffu);
    if ((uint16_t)r != 5u) {
        return CALL_CDECL(0x579ce0, (void *)local, w);
    }
    return CALL_CDECL(0x57a4b0, (void *)local, w);
}
