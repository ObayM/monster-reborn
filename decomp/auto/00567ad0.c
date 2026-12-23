#include "../decomp.h"

/* returns 1 when the low 16 bits of Bits_Get20 are < 0x15 and the low 16 bits of sub_402740 are 2 */
GAME_FN(0x567ad0, CDECLCALL, uint32_t, sub_567ad0, (uint32_t value)) {
    uint16_t a = (uint16_t)CALL_CDECL(0x4025d0, value);
    if (a < 0x15) {
        uint16_t b = (uint16_t)CALL_CDECL(0x402740, value);
        if (b == 2) {
            return 1;
        }
    }
    return 0;
}
