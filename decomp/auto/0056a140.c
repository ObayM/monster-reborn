#include "../decomp.h"

/* checks a slot's flags and whether a player/card index matches the lookup result */
GAME_FN(0x56a140, CDECLCALL, uint32_t, sub_56a140_56a140, (uint32_t a, uint32_t b, int32_t c)) {
    uint32_t s = b & 1;
    int32_t r;
    if ((FIELD(uint16_t, 0xa55d74, c * 144 + s * 3396) & 0xfff) == 0)
        return 0;
    if (c >= 5)
        return 0;
    r = (int32_t)CALL_CDECL(0x5699c0, 0x58a);
    if (r > 0)
        return 0;
    if (a != b) {
        r = (int32_t)CALL_CDECL(0x56da10, b, c, 0x4c4);
        if (r < 0)
            return 0;
        if (FIELD(uint8_t, 0xa55dc1, r * 2 + c * 144 + s * 3396) != a)
            return 0;
    }
    return 1;
}
