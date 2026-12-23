#include "../decomp.h"

/* updates the 0xa57840 state word and 0xa558ac counter from the 0xa550a0-0xa550a7 globals, then polls 0x413b80 */
GAME_FN(0x407880, CDECLCALL, uint32_t, sub_407880_ADDR, (void)) {
    uint32_t b15 = (GAME_VAR(uint32_t, 0xa550a0) & 0xffffu) >> 15;
    uint8_t al = GAME_VAR(uint8_t, 0xa558ac);
    uint32_t valA4 = GAME_VAR(uint32_t, 0xa550a4) & 0xffffu;
    uint32_t valA2 = GAME_VAR(uint16_t, 0xa550a2);
    uint32_t valA6 = GAME_VAR(uint16_t, 0xa550a6);

    if ((al & 0x7f) == 0) {
        uint32_t eax;
        uint32_t bits;
        uint32_t t;

        GAME_VAR(uint16_t, 0xa57840) &= (uint16_t)0xfffb;
        t = ((uint32_t)GAME_VAR(uint8_t, 0xa57840) ^ (b15 & 0xffu)) & 1u;
        GAME_VAR(uint16_t, 0xa57840) ^= (uint16_t)t;

        if (valA6 != 0) {
            eax = valA6 - 1;
        } else {
            eax = 1u - b15;
        }
        eax &= 1u;

        bits = ((valA4 & 7u) << 3) | (valA2 & 7u);
        bits = (bits << 7) | eax;
        bits = (bits << 1) | (GAME_VAR(uint32_t, 0xa57840) & 0xc0fdu);
        GAME_VAR(uint16_t, 0xa57840) = (uint16_t)bits;

        CALL_CDECL(0x413af0, valA2);
        CALL_CDECL(0x413b30, valA6 - 1u, valA4);

        {
            uint32_t x = GAME_VAR(uint32_t, 0xa558ac);
            uint32_t d = ((x + 1u) ^ x) & 0x7fu;
            GAME_VAR(uint32_t, 0xa558ac) = x ^ d;
        }
    }

    {
        uint32_t r = CALL_CDECL(0x413b80);
        if (r != 0) {
            return r;
        }
        {
            uint32_t y = GAME_VAR(uint32_t, 0xa558ac) & 0xffffbfffu;
            GAME_VAR(uint32_t, 0xa558ac) = y;
            return y;
        }
    }
}
