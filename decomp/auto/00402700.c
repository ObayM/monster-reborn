#include "../decomp.h"

/* returns bits 17..19 of the value from 0x4025f0 when the 0x4025d0 result is 0x15 or 0x16, else 0 */
GAME_FN(0x402700, CDECLCALL, uint32_t, sub_402700_402700, (uint32_t param_1)) {
    uint32_t t = CALL_CDECL(0x4025d0, param_1) & 0xffff;
    if (t >= 0x15 && t <= 0x16) {
        uint32_t v = CALL_CDECL(0x4025f0, param_1);
        return (v >> 0x11) & 7;
    }
    return 0;
}
