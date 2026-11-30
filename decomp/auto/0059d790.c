#include "../decomp.h"

/* Scans both players' slots 5..9 for card id 0x51a; when the flag test passes, triggers effects and returns 1 */
GAME_FN(0x59d790, CDECLCALL, uint32_t, sub_59d790_59d790, (void)) {
    uint32_t result = 0;
    uint32_t loop = 0;
    do {
        uint32_t side = (GAME_VAR(uint8_t, 0xa577fa) & 1) ^ loop;
        uint32_t ebx = 5;
        uint8_t *p = (uint8_t *)0xa560d0 + (side & 1) * 0x351 * 4;
        do {
            uint32_t id = FIELD(uint32_t, p, -0x8c) & 0xfff;
            uint16_t r = (uint16_t)CALL_CDECL(0x4022e0, id);
            if (r == 0x51a && FIELD(uint16_t, p, -0x84) != 0) {
                uint32_t a0 = (side != 0 ? 0x8000u : 0u) | 0x88u;
                CALL_CDECL(0x5b9170, a0, ebx, 0, 0);
                uint32_t v = FIELD(uint32_t, p, 0);
                uint32_t b = FIELD(uint8_t, p, -0x86);
                if (((b >> 1) & ~(v >> 5) & ~(v >> 1) & 1) != 0) {
                    uint32_t s = GAME_VAR(uint8_t, 0xa577fa) & 1;
                    CALL_CDECL(0x578390, side, id, ebx);
                    uint16_t w = FIELD(uint16_t, p, -0x84);
                    uint32_t x = (uint32_t)(uint16_t)(w >> ((s << 3) & 31)) & 0xff;
                    CALL_CDECL(0x5784e0, s, x * 300);
                    s ^= 1;
                    w = FIELD(uint16_t, p, -0x84);
                    x = (uint32_t)(uint16_t)(w >> ((s << 3) & 31)) & 0xff;
                    CALL_CDECL(0x5784e0, s, x * 300);
                    result = 1;
                }
            }
            ebx++;
            p += 0x90;
        } while ((int32_t)ebx < 10);
        loop++;
    } while ((int32_t)loop < 2);
    return result;
}
