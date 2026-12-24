#include "../decomp.h"

/* Scans the entries of one of two side-tables; returns 1 if an entry satisfies a set of filter checks */
GAME_FN(0x5b5120, CDECLCALL, uint32_t, sub_5b5120_5b5120, (uint8_t *param_1)) {
    uint32_t bit = param_1[2] & 1;
    if ((int32_t)CALL_CDECL(0x56a200, 1 - bit, 0xffffffffu) <= 0)
        return 0;

    bit = param_1[2] & 1;
    uint32_t off = bit * 0xd44;
    if (GAME_VAR(uint32_t, 0xa56430 + off) & 0x20000)
        return 0;
    uint32_t count = GAME_VAR(uint8_t, 0xa55d68 + off);
    if (count == 0)
        return 0;

    uint32_t i = 0;
    for (;;) {
        uint16_t w = GAME_VAR(uint16_t, 0xa56434 + off + 4 * i);
        uint32_t id = (uint32_t)w & 0xfff;

        if (CALL_CDECL(0x402690, id) != 0) {
            if (CALL_CDECL(0x567a00, id) == 0) {
                uint32_t v1 = CALL_CDECL(0x4026c0, id);
                if ((uint16_t)v1 > 4) {
                    uint32_t v2 = CALL_CDECL(0x4026c0, id);
                    if ((uint16_t)v2 < 7)
                        return 1;
                    bit = param_1[2] & 1;
                    if (CALL_CDECL(0x569d50, bit) != 0)
                        return 1;
                }
            }
        }

        bit = param_1[2] & 1;
        i++;
        off = bit * 0xd44;
        count = GAME_VAR(uint8_t, 0xa55d68 + off);
        if (!((int32_t)i < (int32_t)count))
            break;
    }
    return 0;
}
