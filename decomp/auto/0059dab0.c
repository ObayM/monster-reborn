#include "../decomp.h"

/* scans both players' 5 monster slots for card id 0x59a with a nonzero counter and the flag test passing; triggers the effect, returns 1 if any fired */
GAME_FN(0x59dab0, CDECLCALL, uint32_t, sub_59dab0_59dab0, (void)) {
    uint32_t outer = 0;
    uint32_t result = 0;
    for (;;) {
        uint32_t p = (GAME_VAR(uint8_t, 0xa577fa) & 1) ^ outer;
        uint32_t pi = p & 1;
        uint8_t *base = (uint8_t *)0xa55e00 + pi * 0x351 * 4;
        int32_t slot = 0;
        do {
            uint32_t ebx = FIELD(uint32_t, base, -0x8c) & 0xfff;
            uint32_t esi = FIELD(uint16_t, base, -0x84);
            if ((uint16_t)CALL_CDECL(0x4022e0, ebx) == 0x59a && esi != 0) {
                uint32_t arg = (p != 0 ? 0x8000u : 0u) | 0x88u;
                CALL_CDECL(0x5b9170, arg, (uint32_t)slot, 0, 0);
                uint32_t v = FIELD(uint32_t, base, 0);
                uint32_t b = FIELD(uint8_t, base, -0x86);
                if ((((b >> 1) & ~(v >> 5) & ~(v >> 1)) & 1) != 0) {
                    CALL_CDECL(0x578390, p, ebx, (uint32_t)slot);
                    outer = 0;
                    if ((int32_t)esi > 0) {
                        outer = esi;
                        do {
                            CALL_CDECL(0x5784e0, 1 - p, 0x1f4);
                            esi--;
                        } while (esi != 0);
                    }
                    result = 1;
                }
            }
            base += 0x90;
            slot++;
        } while (slot <= 4);
        outer++;
        if (!((int32_t)outer < 2)) break;
    }
    return result;
}
