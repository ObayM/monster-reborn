#include "../decomp.h"

GAME_FN(0x5bd210, CDECLCALL, uint32_t, Net_SendDeck, (void)) {
    uint32_t a = GAME_VAR(uint32_t, ADDR(Deck_MainCount));
    uint32_t b = GAME_VAR(uint32_t, ADDR(Deck_FusionCount));
    uint32_t acount = a & 0xffffu;
    uint32_t bcount = b & 0xffffu;
    uint8_t *out = &GAME_VAR(uint8_t, ADDR(Net_Outgoing));

    Net_Outgoing = 0xf004u;
    GAME_VAR(uint16_t, 0xa58162) = (uint16_t)(((b & 0xffu) << 8) | (a & 0xffu));

    if (acount != 0) {
        uint8_t *src = &GAME_VAR(uint8_t, ADDR(Deck_Main));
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
        uint8_t *src = &GAME_VAR(uint8_t, ADDR(Deck_Fusion));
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

    return CALL(Net_SendPacket, 0xa58160u, (acount + bcount + 2u) * 2u);
}
