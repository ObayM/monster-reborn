#include "../decomp.h"

/* checks a slot's state for the current player and triggers an action (0x575210 or 0x5ad960); returns 1 if it did */
GAME_FN(0x5b77f0, CDECLCALL, uint32_t, sub_5b77f0_5b77f0, (uint32_t p1, uint32_t p2, int32_t p3)) {
    int32_t st;
    uint32_t pl;
    uint16_t flags;

    if (p3 == 0) {
        CALL_CDECL(0x5b08b0, (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1));
        {
            uint16_t v = (uint16_t)GAME_VAR(uint32_t, 0xa579ac);
            uint32_t bit = ((uint32_t)v >> (p2 & 31)) & 1;
            st = (int32_t)(bit != 0) - 1;
        }
    } else {
        st = (int32_t)CALL_CDECL(0x5adec0, p1, p2);
    }

    if (CALL_CDECL(0x56b5a0, p1, p2) == 0)
        return 0;

    if (st == 0) {
        pl = GAME_VAR(uint32_t, 0xa577fa) & 1;
        flags = GAME_VAR(uint16_t, 0xa55d7a + p2 * 0x90 + pl * 0xd44);
        if (flags & 2) {
            if (!(flags & 1))
                return 0;
        } else {
            uint32_t r;
            if (CALL_CDECL(0x570a70, pl) == 0)
                return 0;
            pl = GAME_VAR(uint8_t, 0xa577fa) & 1;
            r = GAME_VAR(uint16_t, 0xa55d74 + p2 * 0x90 + pl * 0xd44) & 0xfff;
            if (CALL_CDECL(0x5675f0, r) != 0) {
                if (CALL_CDECL(0x570b40, (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1)) == 0)
                    return 0;
                if (CALL_CDECL(0x569cb0, (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1)) == 0)
                    return 0;
            }
            CALL_CDECL(0x5ad960, (uint32_t)(GAME_VAR(uint8_t, 0xa577fa) & 1), p2);
            return 1;
        }
    } else if (st == 1) {
        pl = GAME_VAR(uint32_t, 0xa577fa) & 1;
        if (GAME_VAR(uint8_t, 0xa55d7a + p2 * 0x90 + pl * 0xd44) & 1)
            return 0;
    } else {
        return 0;
    }

    CALL_CDECL(0x575210, pl, p2, 0, 0, 1);
    return 1;
}
