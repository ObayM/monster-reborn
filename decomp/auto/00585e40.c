#include "../decomp.h"

/* checks a flag on an object and may invoke 0x578bb0 with a derived 1-bit argument */
GAME_FN(0x585e40, CDECLCALL, uint32_t, sub_585e40, (uint8_t *obj)) {
    uint32_t result = (uint32_t)obj;

    if ((obj[4] & 4) == 0) {
        uint32_t bit = obj[2] & 1;
        result = CALL_CDECL(0x578bb0, 1 - bit, 5, 1);
    }

    return result & 0xffff0000u;
}
