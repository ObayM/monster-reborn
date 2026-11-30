#include "../decomp.h"

/* returns 0 if a matching card/effect is present for the given player/slot, else 1 */
GAME_FN(0x569e10, CDECLCALL, uint32_t, sub_569e10_569e10, (uint32_t param_1, uint32_t param_2)) {
    uint32_t p = param_1 & 1;
    uint32_t off = p * 0xd44;
    int32_t i = 0;
    if (GAME_VAR(uint16_t, 0xa563ae + off) != 0) {
        uint32_t pb = 0xa563f0 + off;
        do {
            if ((GAME_VAR(uint8_t, pb) & 0xf) == 2) {
                uint16_t w = GAME_VAR(uint16_t, pb - 0x40);
                uint32_t lo = (w & 0xff) & 1;
                uint32_t hi = (w >> 8) & 0xff;
                uint32_t e = hi * 0x90 + lo * 0xd44;
                uint32_t id = CALL_CDECL(0x4022e0, GAME_VAR(uint16_t, 0xa55d74 + e) & 0xfff);
                if ((uint16_t)id == 0x528 && param_2 == GAME_VAR(uint8_t, pb + 1)) {
                    uint32_t d = GAME_VAR(uint32_t, 0xa55e00 + e);
                    uint8_t c = GAME_VAR(uint8_t, 0xa55d7a + e);
                    uint32_t r = (uint32_t)(c >> 1) & ~(d >> 5) & ~(d >> 1);
                    if (r & 1)
                        return 0;
                }
            }
            i++;
            pb += 2;
        } while (i < (int32_t)GAME_VAR(uint16_t, 0xa563ae + off));
    }
    for (uint32_t u = 0; u < 2; u++) {
        uint32_t o = (u & 1) * 0xd44;
        int32_t cnt = GAME_VAR(uint8_t, 0xa55d6c + o);
        if (cnt > 0) {
            uint32_t pc = 0xa569e8 + o;
            int32_t k = 0;
            do {
                if (GAME_VAR(uint8_t, pc) == 0x40) {
                    uint32_t b = GAME_VAR(uint8_t, pc + 1);
                    if (param_1 == (b & 1) && param_2 == (b >> 4))
                        return 0;
                }
                k++;
                pc += 2;
            } while (k < cnt);
        }
    }
    return 1;
}
