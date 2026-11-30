#include "../decomp.h"

/* checks whether a card passes the condition flags in global 0xa577ec; returns 0 or 1 */
GAME_FN(0x598c40, CDECLCALL, uint32_t, sub_598c40, (uint32_t param_1, int32_t param_2, uint32_t param_3)) {
    uint32_t res = 0;
    uint32_t flags;

    if ((uint16_t)CALL_CDECL(0x4025d0, param_3) == 0x15) {
        if (GAME_VAR(uint32_t, 0xa577ec) & 8) res = 1;
    } else {
        if (param_2 <= 4) {
            if (CALL_CDECL(0x567620, param_3, 0xffffffff) != 0 && (GAME_VAR(uint32_t, 0xa577ec) & 0x20)) {
                return 1;
            }
            return 0;
        }
        if (GAME_VAR(uint32_t, 0xa577ec) & 4) res = 1;
    }

    if ((uint16_t)CALL_CDECL(0x402700, param_3) == 3 ||
        CALL_CDECL(0x598b50, param_1, param_2, param_3) != 0) {
        flags = GAME_VAR(uint32_t, 0xa577ec);
        if ((flags & 0x10) || (flags & 0x10000)) res = 1;
    }

    if ((uint16_t)CALL_CDECL(0x4022e0, param_3) == 0x409) {
        if (CALL_CDECL(0x5699c0, 0x2ef) == 0) res = 0;
    }

    {
        uint32_t t = (uint16_t)CALL_CDECL(0x402700, param_3);
        int set = 0;
        if (t == 2) {
            if (GAME_VAR(uint32_t, 0xa577ec) & 0x20000) set = 1;
        } else if (t == 4) {
            uint32_t u = (uint16_t)CALL_CDECL(0x4025d0, param_3);
            if (u == 0x15) {
                if (GAME_VAR(uint32_t, 0xa577ec) & 0x80000) set = 1;
            } else if (u == 0x16) {
                if (GAME_VAR(uint32_t, 0xa577ec) & 0x40000) set = 1;
            }
        }
        if (set) res = 1;
    }

    if ((uint16_t)CALL_CDECL(0x4022e0, param_3) == 0x603) res = 0;
    return res;
}
