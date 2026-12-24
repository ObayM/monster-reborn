#include "../decomp.h"

/* advances a 7-bit phase counter and kicks an update routine when it wraps; clears bit 14 of the state word if the poll returns 0 */
GAME_FN(0x407ac0, CDECLCALL, uint32_t, sub_407ac0, (void)) {
    if ((GAME_VAR(uint32_t, 0xa558ac) & 0x7f) == 0) {
        uint32_t a = GAME_VAR(uint32_t, 0xa550a4) & 0xffff;
        uint32_t d = GAME_VAR(uint32_t, 0xa550a0) & 0xffff;
        a += GAME_VAR(uint16_t, 0xa550a2);
        d >>= 15;
        CALL_CDECL(0x486cc0, d, a);
        uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
        uint32_t t = ((v + 1) ^ v) & 0x7f;
        GAME_VAR(uint32_t, 0xa558ac) = v ^ t;
    }
    uint32_t r = CALL_CDECL(0x486d30);
    if (r == 0) {
        r = GAME_VAR(uint32_t, 0xa558ac) & ~0x4000u;
        GAME_VAR(uint32_t, 0xa558ac) = r;
    }
    return r;
}
