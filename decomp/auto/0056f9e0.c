#include "../decomp.h"

/* returns the 16-bit value at +8 of a zone slot's card or of an attached card with id 0x5a8, else 0 */
GAME_FN(0x56f9e0, CDECLCALL, uint32_t, sub_56f9e0, (uint32_t param_1, int32_t param_2)) {
    uint32_t side = param_1 & 1;
    uint32_t base = (uint32_t)param_2 * 0x90 + side * 0xd44;
    uint32_t card = *(uint16_t *)(0xa55d74 + base) & 0xfff;
    uint32_t iVar7 = CALL_CDECL(0x56c460, param_1, param_2);
    uint32_t r;
    int32_t i;

    if ((uint16_t)card == 0) {
        return iVar7 & 0xffff0000;
    }
    r = CALL_CDECL(0x402650, card);
    if (param_2 < 5 && (*(uint8_t *)(0xa55d7a + base) & 2) != 0) {
        if (*(uint16_t *)(0xa55d7e + base) != 0) {
            uint8_t *p = (uint8_t *)(0xa55dc0 + base);
            i = 0;
            do {
                uint16_t w = *(uint16_t *)(p - 0x40);
                uint32_t s = w & 1;
                uint32_t idx = (w >> 8) & 0xff;
                uint32_t off = s * 0xd44 + idx * 0x90;
                if ((*p & 0xf) == 1
                    && (*(uint32_t *)(0xa55d74 + off) & 0xfff) != 0
                    && (*(uint8_t *)(0xa55e00 + off) & 0x20) == 0
                    && (GAME_VAR(uint32_t, 0xa577ec) & 0x10000) == 0
                    && (GAME_VAR(uint32_t, 0xa577ec) & 0x10) == 0
                    && (iVar7 == 0
                        || (uint16_t)CALL_CDECL(0x4025d0, *(uint16_t *)(0xa55d74 + off) & 0xfff) == 0x15)
                    && (uint16_t)CALL_CDECL(0x4022e0, *(uint16_t *)(0xa55d74 + off) & 0xfff) == 0x5a8) {
                    r = (r & 0xffff0000) | *(uint16_t *)(0xa55d7c + off);
                }
                i++;
                p += 2;
            } while (i < (int32_t)*(uint16_t *)(0xa55d7e + base));
        }
    }
    return r;
}
