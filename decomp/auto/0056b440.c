#include "../decomp.h"

/* scans both sides' card slots for a card id 0x48a with certain flag bits clear, then checks its linked entries */
GAME_FN(0x56b440, CDECLCALL, uint32_t, sub_56b440_56b440, (uint32_t a1, uint32_t cnt)) {
    uint32_t side;
    if (cnt == 0) return 0;
    for (side = 0; (int32_t)side < 2; side++) {
        uint32_t ebp = 0x168;
        uint32_t pa = 0xa560d0 + (side & 1) * 0x351 * 4;
        do {
            uint32_t r = CALL_CDECL(0x4022e0, (uint32_t)(GAME_VAR(uint16_t, pa - 0x8c) & 0xfff));
            if ((uint16_t)r == 0x48a) {
                uint32_t v = GAME_VAR(uint32_t, pa);
                uint8_t d = GAME_VAR(uint8_t, pa - 0x86);
                if ((((uint32_t)(d >> 1)) & ~(v >> 5) & ~(v >> 1) & 1) != 0) {
                    int32_t k = 0;
                    for (;;) {
                        uint32_t idx, wa, fa;
                        uint32_t t;
                        if (k >= (int32_t)GAME_VAR(uint16_t, pa - 0x82)) return 1;
                        idx = ebp + (side & 1) * 0x6a2 + (uint32_t)k;
                        wa = 0xa55d80 + idx * 2;
                        fa = 0xa55dc0 + idx * 2;
                        t = GAME_VAR(uint8_t, fa) & 0xf;
                        if (t == 9) {
                            uint32_t rr = CALL_CDECL(0x5674e0, a1, (uint32_t)GAME_VAR(uint16_t, wa));
                            if (rr == 0) break;
                            if ((int32_t)cnt < 0) return 1;
                        } else if (t == 0xb) {
                            uint32_t g = CALL_CDECL(0x402460, 0x48a);
                            if (GAME_VAR(uint16_t, wa) == (uint16_t)g) {
                                if ((uint32_t)GAME_VAR(uint8_t, fa + 1) == cnt) break;
                            }
                        }
                        k++;
                    }
                }
            }
            ebp += 0x48;
            pa += 0x90;
        } while ((int32_t)ebp <= 0x2d0);
    }
    return 0;
}
