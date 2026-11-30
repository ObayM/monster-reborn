#include "../decomp.h"

/* updates flag bits in 0xa57840 from 0xa550a0 and advances the 7-bit counter at 0xa558ac */
GAME_FN(0x407960, CDECLCALL, void, sub_407960_407960, (void)) {
    uint32_t b = GAME_VAR(uint32_t, 0xa550a0);
    uint32_t hi = GAME_VAR(uint16_t, 0xa550a2);
    uint32_t bit = (b & 0xffff) >> 15;
    if ((GAME_VAR(uint8_t, 0xa558ac) & 0x7f) == 0) {
        GAME_VAR(uint8_t, 0xa57840) |= 4;
        uint16_t x = (uint16_t)(((GAME_VAR(uint8_t, 0xa57840) ^ bit)) & 1);
        GAME_VAR(uint16_t, 0xa57840) ^= x;
        uint32_t t = ((uint32_t)(int32_t)((int8_t)(bit + 1) * (int8_t)0xfe)) & 2;
        uint32_t c = GAME_VAR(uint32_t, 0xa57840) & 0xe8fd;
        uint32_t cl = ((hi & 7) | 0x28) & 0xff;
        uint32_t r = (t ^ c) | (cl << 8);
        GAME_VAR(uint16_t, 0xa57840) = (uint16_t)r;
        CALL_CDECL(0x413af0, hi);
        CALL_CDECL(0x413b30, 1 - bit, 0xffffffff);
        uint32_t a = GAME_VAR(uint32_t, 0xa558ac);
        GAME_VAR(uint32_t, 0xa558ac) = a ^ (((a + 1) ^ a) & 0x7f);
    }
    if (CALL_CDECL(0x413b80) == 0) {
        GAME_VAR(uint32_t, 0xa558ac) &= 0xffffbfff;
    }
}
