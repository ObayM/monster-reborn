#include "../decomp.h"

/* sets up the global flag word at 0xa54e5c from two boolean bytes, then calls helpers */
GAME_FN(0x5bfeb0, THISCALL, uint32_t, sub_5bfeb0, (uint32_t self, uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t t, d;
    uint16_t v;
    CALL_CDECL(0x5c3bf5, c);
    GAME_VAR(uint32_t, 0xa54e5c) = 0;
    GAME_VAR(uint32_t, 0xa54e50) = 0;
    GAME_VAR(uint32_t, 0xa54e54) = 0;
    GAME_VAR(uint32_t, 0xa54e58) = 0;
    v = (uint16_t)((b & 1) << 3);
    GAME_VAR(uint16_t, 0xa54e5c) = v;
    v ^= (uint16_t)(a & 1);
    GAME_VAR(uint16_t, 0xa54e5c) = v;
    t = GAME_VAR(uint32_t, 0xa54e5c);
    d = (1u << ((1 - (t & 1)) & 31)) & 3;
    v = (uint16_t)(((t & 0xfff9) | (d << 1)));
    GAME_VAR(uint16_t, 0xa54e5c) = v;
    if (GAME_VAR(int32_t, 0x5f3284) < 0x3e8) {
        t = GAME_VAR(uint32_t, 0xa54e5c);
        v = (uint16_t)(((t & 0xfffd) | 4));
        GAME_VAR(uint16_t, 0xa54e5c) = v;
    }
    switch (GAME_VAR(uint32_t, 0x5f3294)) {
    case 0:
    case 1:
        v &= 0xfe7f;
        GAME_VAR(uint16_t, 0xa54e5c) = v;
        break;
    case 3:
        v &= 0xfe79;
        GAME_VAR(uint16_t, 0xa54e5c) = v;
        break;
    case 4:
    case 5:
    case 6:
        t = GAME_VAR(uint32_t, 0xa54e5c);
        GAME_VAR(uint16_t, 0xa54e5c) = (uint16_t)((t & 0xfeff) | 0x80);
        break;
    case 7:
        t = GAME_VAR(uint32_t, 0xa54e5c);
        GAME_VAR(uint16_t, 0xa54e5c) = (uint16_t)((t & 0xfe7f) | 6);
        break;
    default:
        break;
    }
    CALL_CDECL(0x5b9e50);
    if (GAME_VAR(uint32_t, 0x5f3294) == 4) {
        if (CALL_CDECL(0x479b30) != 0) {
            GAME_VAR(uint16_t, 0xa54e5c) ^= 1;
        }
    }
    return self;
}
