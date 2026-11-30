#include "../decomp.h"

/* checks both players' five slots; if any satisfies sub_56f6d0()==1, calls 0x5b9170 and then 0x575190 on each such slot */
GAME_FN(0x59cbb0, CDECLCALL, uint32_t, sub_59cbb0, (void)) {
    uint32_t bit = GAME_VAR(uint8_t, 0xa577fa) & 1;
    uint32_t flag = 0;
    int32_t r = (int32_t)CALL_CDECL(0x5699c0, 0x148);
    uint32_t p, i;
    if (r <= 0) return 0;
    for (p = 0; (int32_t)p < 2; p++) {
        uint32_t addr = 0xa55d7a + (p & 1) * 0xd44;
        for (i = 0; (int32_t)i < 5; i++, addr += 0x90) {
            uint16_t w;
            if ((GAME_VAR(uint32_t, addr - 6) & 0xfff) == 0) continue;
            w = GAME_VAR(uint16_t, addr);
            if (!(w & 2)) continue;
            if (w & 1) continue;
            if ((uint16_t)CALL_CDECL(0x56f6d0, p, i) == 1) flag = 1;
        }
    }
    if (!flag) return 0;
    {
        uint32_t a = (1 - bit) ? 0xffffffffu : 0;
        a = (a & 0x8000) | 0x1e;
        CALL_CDECL(0x5b9170, a, 0x148, 1, 0);
    }
    for (p = 0; (int32_t)p < 2; p++) {
        uint32_t addr = 0xa55d7a + (p & 1) * 0xd44;
        for (i = 0; (int32_t)i < 5; i++, addr += 0x90) {
            uint16_t w;
            if ((GAME_VAR(uint32_t, addr - 6) & 0xfff) == 0) continue;
            w = GAME_VAR(uint16_t, addr);
            if (!(w & 2)) continue;
            if (w & 1) continue;
            if ((uint16_t)CALL_CDECL(0x56f6d0, p, i) == 1) {
                uint32_t id = CALL_CDECL(0x402460, 0x148) & 0xffff;
                CALL_CDECL(0x575190, p, i, 0, 0, id);
            }
        }
    }
    return 1;
}
