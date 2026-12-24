#include "../decomp.h"

/* checks a flag word pattern and compares a byte against its low bit */
GAME_FN(0x582bf0, CDECLCALL, uint32_t, sub_582bf0, (uint32_t p)) {
    uint16_t w = FIELD(uint16_t, (uint8_t *)p, 0x2);
    if ((w & 0x3000) != 0x1000) {
        return 1;
    }
    if ((w & 0xfc0) != 0x480) {
        return 0;
    }
    return FIELD(uint8_t, (uint8_t *)p, 0x10) != (uint8_t)(w & 1);
}
