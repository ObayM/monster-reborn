#include "../decomp.h"

/* checks whether a card can be played/summoned for a side, showing a message code when it cannot; returns flag bits */
GAME_FN(0x5aab90, CDECLCALL, uint32_t, Card_CheckPlayable_5aab90, (uint32_t p1, uint32_t p2)) {
    uint32_t local_4 = 0;
    uint32_t a = 1;
    uint32_t b = 0x10;
    uint32_t idx;

    if ((uint16_t)p2 == 0) return 0;
    if (CALL_CDECL(0x402690, p2) == 0) return 0;
    idx = p2 & 0xffff;
    if (CALL_CDECL(0x56b440, idx, 0xffffffff) != 0) {
        if (p1 == (GAME_VAR(uint32_t, 0xa54e5c) & 1))
            CALL_CDECL(0x45e240, 0x10);
        return 0;
    }
    if (CALL_CDECL(0x570a10, p1, idx) == 0) {
        if (p1 == (GAME_VAR(uint32_t, 0xa54e5c) & 1))
            CALL_CDECL(0x45e240, 0x17);
        return 0;
    }
    if (CALL_CDECL(0x567a00, p2) != 0) return 0;
    if (CALL_CDECL(0x570a70, p1) == 0) {
        if (CALL_CDECL(0x5699c0, 0x47f) != 0) b = 0;
        a = 0;
        if (p1 == (GAME_VAR(uint32_t, 0xa54e5c) & 1))
            CALL_CDECL(0x45e240, 0x11);
    }
    if ((uint16_t)CALL_CDECL(0x4022e0, p2) == 0x4e2) {
        if (GAME_VAR(uint8_t, 0xa55d68 + (p1 & 1) * 0xd44) == 1) {
            if (CALL_CDECL(0x56a000, p1) != 0) local_4 = a;
        }
    }
    {
        uint32_t t = CALL_CDECL(0x4026c0, p2) & 0xffff;
        if (t <= 4) {
            if (CALL_CDECL(0x56a000, p1) == 0) {
                if (p1 == (GAME_VAR(uint32_t, 0xa54e5c) & 1))
                    CALL_CDECL(0x45e240, 0xb);
                return local_4;
            }
        } else {
            int32_t n = (int32_t)CALL_CDECL(0x56a200, p1, 0xffffffff);
            int32_t lim = (t <= 6) ? 1 : 2;
            if (n < lim) {
                if (p1 == (GAME_VAR(uint32_t, 0xa54e5c) & 1))
                    CALL_CDECL(0x45e240, 0);
                return local_4;
            }
            if (CALL_CDECL(0x5aab30, p1, 0) == 0) {
                if (p1 == (GAME_VAR(uint32_t, 0xa54e5c) & 1))
                    CALL_CDECL(0x45e240, 0xb);
                return local_4;
            }
        }
    }
    return local_4 | (b | a);
}
