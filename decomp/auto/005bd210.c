#include "../decomp.h"

GAME_FN(0x5bd210, CDECLCALL, uint32_t, Packet_Build_5bd210, (void)) {
    uint32_t a = GAME_VAR(uint32_t, 0xa54f3c);
    uint32_t b = GAME_VAR(uint32_t, 0xa54f40);
    uint32_t acount = a & 0xffffu;
    uint32_t bcount = b & 0xffffu;
    uint8_t *out = &GAME_VAR(uint8_t, 0xa58160);

    GAME_VAR(uint16_t, 0xa58160) = 0xf004u;
    GAME_VAR(uint16_t, 0xa58162) = (uint16_t)(((b & 0xffu) << 8) | (a & 0xffu));

    if (acount != 0) {
        uint8_t *src = &GAME_VAR(uint8_t, 0xa54e60);
        uint8_t *dst = out + 4;
        uint32_t n = acount >> 1;

        while (n != 0) {
            *(volatile uint32_t *)dst = *(volatile uint32_t *)src;
            src += 4;
            dst += 4;
            --n;
        }
        if ((acount & 1u) != 0) {
            *(volatile uint16_t *)dst = *(volatile uint16_t *)src;
        }
    }

    if (bcount != 0) {
        uint8_t *src = &GAME_VAR(uint8_t, 0xa54f1e);
        uint8_t *dst = out + (acount + 2u) * 2u;
        uint32_t n = bcount >> 1;

        while (n != 0) {
            *(volatile uint32_t *)dst = *(volatile uint32_t *)src;
            src += 4;
            dst += 4;
            --n;
        }
        if ((bcount & 1u) != 0) {
            *(volatile uint16_t *)dst = *(volatile uint16_t *)src;
        }
    }

    return CALL_CDECL(0x443e40, 0xa58160u, (acount + bcount + 2u) * 2u);
}
