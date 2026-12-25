#include "../decomp.h"

/* moves the cards in the places of the mask to the hand, the deck, the graveyard or out of play, returns which ones went */
GAME_FN(0x576960, CDECLCALL, uint32_t, Field_SendCards, (uint16_t *p1, uint32_t p2, int32_t p3, uint32_t p4)) {
    uint32_t old = GAME_VAR(uint32_t, Place_Leaving);
    uint32_t bit = (p4 >> 1) & 1;
    uint32_t mask = CALL(Field_KeepAffected, p1, p2, bit);
    uint32_t side, slot;
    int32_t sh;

    for (side = 0; (int32_t)side < 2; side++) {
        uint32_t s = (GAME_VAR(uint8_t, Duel_Phase) & 1) ^ side;
        sh = (int32_t)(s << 4);
        for (slot = 0; (int32_t)slot <= 10; slot++, sh++) {
            if (mask & (1u << (sh & 31))) {
                CALL(Place_MarkLeaving, s, slot, bit, (uint32_t)*p1);
            }
        }
    }

    if (GAME_VAR(uint32_t, Place_Leaving) != 0) {
        CALL(Field_UpdateNegation);
        if (CALL(Field_CountActiveBoth, 0x453) != 0) {
            p4 |= 0x10000;
        }
        CALL(Trigger_Hold);
        GAME_VAR(uint32_t, Place_Leaving) = mask | old;
        for (side = 0; (int32_t)side < 2; side++) {
            uint32_t s = (GAME_VAR(uint8_t, Duel_Phase) & 1) ^ side;
            int32_t off = 0;
            sh = (int32_t)(s << 4);
            slot = 0;
            for (;;) {
                uint32_t b = 1u << (sh & 31);
                if (mask & b) {
                    uint32_t w = (uint32_t)*(uint16_t *)(Place_Card + off + (s & 1) * 0xd44) & 0xfff;
                    int32_t r = (int32_t)CALL(Card_IsFusion, w);
                    int32_t t = p3;
                    uint32_t v;
                    if (r != 0 && (p3 == 0xb || p3 == 0xd)) {
                        t = 0xc;
                    }
                    GAME_VAR(uint32_t, Place_Leaving) = GAME_VAR(uint32_t, Place_Leaving) & ~b;
                    v = p1[1];
                    CALL(Place_SendCard, s, slot, t,
                               (uint32_t)((((v >> 14) & 1) ^ (v & 1)) != s) + p4,
                               (uint32_t)*p1);
                }
                slot++;
                off += 0x90;
                sh++;
                if (off > 0x5a0) break;
            }
        }
        CALL(Trigger_Release);
    }
    return GAME_VAR(uint32_t, Place_Leaving) ^ old;
}
