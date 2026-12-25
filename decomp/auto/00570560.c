#include "../decomp.h"

GAME_FN(0x570560, CDECLCALL, uint32_t, Place_CountCards, (uint32_t side, int32_t what)) {
    uint32_t idx = side & 1;
    uint8_t *base = (uint8_t *)(ADDR(Player_HandCount) + idx * 0xd44);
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
