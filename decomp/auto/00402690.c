#include "../decomp.h"

/* returns 1 if the 16-bit value from Bits_Get20 is nonzero and below 0x15 */
GAME_FN(0x402690, CDECLCALL, uint32_t, sub_402690_402690, (uint32_t value)) {
    uint16_t a = (uint16_t)CALL_CDECL(0x4025d0, value);
    if (a != 0) {
        uint16_t b = (uint16_t)CALL_CDECL(0x4025d0, value);
        if (b < 0x15) {
            return 1;
        }
    }
    return 0;
}
