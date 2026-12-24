#include "../decomp.h"

/* checks an object's packed flags and state byte, then queries another handler */
GAME_FN(0x5831f0, CDECLCALL, uint32_t, sub_5831f0_5831f0, (uint8_t *obj)) {
    uint32_t word = *(uint16_t *)(obj + 2);

    if ((word & 0xfc0) != 0x480) {
        return 0;
    }

    uint32_t side = obj[0x10];
    if (side == (word & 1)) {
        return 0;
    }

    uint32_t index = obj[0x11];
    uint32_t result = CALL_CDECL(0x56c510, side, index);
    return result != 0;
}
