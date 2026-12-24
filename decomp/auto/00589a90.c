#include "../decomp.h"

/* reads a status flag from an 8-byte record and dispatches on a global mode byte (0x7f/0x80) */
GAME_FN(0x589a90, CDECLCALL, uint32_t, sub_589a90_589a90, (uint8_t *param)) {
    if ((param[4] & 4) == 0) {
        uint32_t b = *(uint8_t *)0xa55c8a;
        if (b == 0x7f) {
            uint32_t d = param[2] & 1;
            uint32_t w = *(uint16_t *)0xa57822;
            uint32_t r = CALL_CDECL(0x575970, 1 - d, w, 1);
            return r & 0xffff0000u;
        }
        if (b == 0x80) {
            uint32_t d = param[2] & 1;
            uint32_t c = param[6] & 1;
            if (c == d) {
                uint32_t r = CALL_CDECL(0x5bcdc0, c, 1, 0, 0);
                return r & 0xffff0000u;
            } else {
                uint32_t r = CALL_CDECL(0x5bcec0, d);
                return (r & 0xffff0000u) | 0x7f;
            }
        }
    }
    return ((uint32_t)param) & 0xffff0000u;
}
