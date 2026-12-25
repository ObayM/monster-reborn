#include "../decomp.h"

/* scans a 2x11 table for a helper match and returns a masked 4-bit table value */
GAME_FN(0x56fbc0, CDECLCALL, uint32_t, sub_56fbc0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t outer;
    uint32_t inner;
    uint32_t last = 0;
    uint32_t e = param_1 & 1u;
    uint32_t off = param_2 * 0x90u + e * 0xd44u;

    if ((GAME_VAR(uint32_t, 0xa55d74u + off) & 0x0fffu) == 0u)
        return 0u;

    for (outer = 0u; outer < 2u; ++outer) {
        for (inner = 0u; inner <= 10u; ++inner) {
            uint32_t r = CALL(FindTableEntry_56dc10, outer, inner, param_1, param_2);
            if ((int32_t)r >= 0) {
                uint32_t sum = r + inner * 0x48u;
                uint32_t ecx = sum + (outer & 1u) * 0x6a2u;
                uint8_t v = (uint8_t)(GAME_VAR(uint8_t, 0xa55dc0u + ecx * 2u) & 0x0fu);
                return (sum & 0xffff0000u) | (uint32_t)v;
            }
            last = r;
        }
    }

    return last & 0xffff0000u;
}
