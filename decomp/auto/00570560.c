#include "../decomp.h"

/* reads a field of a per-side (param & 1) state record; param2 selects which field, 0xb-0xf are special cases */
GAME_FN(0x570560, CDECLCALL, uint32_t, Duel_GetSideField_570560, (uint32_t side, int32_t what)) {
    uint32_t idx = side & 1;
    uint8_t *base = (uint8_t *)(0xa55d68 + idx * 0xd44);
    switch (what) {
    case 0xb:
        return FIELD(uint8_t, base, 0);
    case 0xc:
        return (uint32_t)FIELD(uint16_t, base, 2) >> 8;
    case 0xd:
        return (uint32_t)FIELD(uint16_t, base, 0) >> 8;
    case 0xe:
        return FIELD(uint8_t, base, 2);
    case 0xf:
        return FIELD(uint8_t, base, 4);
    default:
        return (FIELD(uint32_t, base, 0xc + (uint32_t)what * 0x90) & 0xfff) != 0;
    }
}
