#include "../decomp.h"

/* checks a flag on an object and may invoke Player_SetFlagBit_579930 with a derived 1-bit argument */
GAME_FN(0x58a140, CDECLCALL, uint32_t, sub_58a140, (uint8_t *obj)) {
    uint32_t result = (uint32_t)obj;

    if ((obj[4] & 4) == 0) {
        uint32_t bit = obj[2] & 1;
        result = CALL(Player_SetFlagBit_579930, 1 - bit, 1, 1);
    }

    return result & 0xffff0000u;
}
