#include "../decomp.h"

/* sends this computer's deck and fusion deck to the other player */
GAME_FN(0x5bd210, CDECLCALL, uint32_t, Net_SendDeck, (void)) {
    uint32_t main_word = GAME_VAR(uint32_t, ADDR(Deck_MainCount));
    uint32_t fusion_word = GAME_VAR(uint32_t, ADDR(Deck_FusionCount));
    uint32_t main_count = main_word & 0xffff;
    uint32_t fusion_count = fusion_word & 0xffff;
    uint8_t *out = &GAME_VAR(uint8_t, ADDR(Net_Outgoing));

    Net_Outgoing = 0xf004u;
    Net_OutgoingData = (uint16_t)((fusion_word & 0xff) << 8 | (main_word & 0xff));

    if (main_count != 0) {
        uint8_t *src = &GAME_VAR(uint8_t, ADDR(Deck_Main));
        uint8_t *dst = out + 4;
        uint32_t pairs = main_count >> 1;

        while (pairs != 0) {
            *(volatile uint32_t *)dst = *(volatile uint32_t *)src;
            src += 4;
            dst += 4;
            --pairs;
        }
        if ((main_count & 1) != 0) {
            *(volatile uint16_t *)dst = *(volatile uint16_t *)src;
        }
    }

    if (fusion_count != 0) {
        uint8_t *src = &GAME_VAR(uint8_t, ADDR(Deck_Fusion));
        uint8_t *dst = out + (main_count + 2u) * 2u;
        uint32_t pairs = fusion_count >> 1;

        while (pairs != 0) {
            *(volatile uint32_t *)dst = *(volatile uint32_t *)src;
            src += 4;
            dst += 4;
            --pairs;
        }
        if ((fusion_count & 1) != 0) {
            *(volatile uint16_t *)dst = *(volatile uint16_t *)src;
        }
    }

    return CALL(Net_SendPacket, ADDR(Net_Outgoing), (main_count + fusion_count + 2u) * 2u);
}
