#include "../decomp.h"

/* returns a 4-bit field (bits 25..28) of the value, with special cases when the 16-bit field from Bits_Get20 is 0x15-0x18 */
GAME_FN(0x4026c0, CDECLCALL, uint32_t, sub_4026c0, (uint32_t value)) {
    uint32_t t = CALL_CDECL(0x4025d0, value) & 0xffff;
    if (t >= 0x15) {
        if (t <= 0x17) {
            return 0;
        }
        if (t == 0x18) {
            return 10;
        }
    }
    return (CALL_CDECL(0x4025f0, value) >> 0x19) & 0xf;
}
