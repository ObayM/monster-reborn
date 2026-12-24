#include "../decomp.h"

GAME_FN(0x584cb0, CDECLCALL, uint32_t, sub_584cb0_584cb0, (uint32_t p)) {
    if ((FIELD(uint8_t, p, 4) & 4u) != 0) {
        return p & 0xffff0000u;
    }
    if (GAME_VAR(uint8_t, 0xa55c8a) != 0x80u) {
        return p & 0xffff0000u;
    }
    uint32_t bit = FIELD(uint8_t, p, 2) & 1u;
    uint32_t shift = (16u - (bit << 4)) & 31u;
    uint32_t mask = 0x1fu << shift;
    uint32_t r = CALL_CDECL(0x576940, p, mask);
    return (r & 0xffff0000u) | 0x7fu;
}
