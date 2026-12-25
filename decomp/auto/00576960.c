#include "../types/duel.h"

/* moves the cards in the places of the mask to the hand, the deck, the graveyard or out of play, returns which ones went */
GAME_FN(0x576960, CDECLCALL, uint32_t, Field_SendCards, (uint16_t *card, uint32_t places, int32_t kind, uint32_t how)) {
    uint32_t leaving_before = Place_Leaving;
    uint32_t mode = (how >> 1) & 1;
    uint32_t mask = CALL(Field_KeepAffected, card, places, mode);
    uint32_t side, slot;
    int32_t bit_index;

    for (side = 0; (int32_t)side < 2; side++) {
        uint32_t player = (Duel_Phase & 1) ^ side;
        bit_index = (int32_t)(player << 4);
        for (slot = 0; (int32_t)slot <= 10; slot++, bit_index++) {
            if (mask & (1u << (bit_index & 31))) {
                CALL(Place_MarkLeaving, player, slot, mode, (uint32_t)*card);
            }
        }
    }

    if (Place_Leaving != 0) {
        CALL(Field_UpdateNegation);
        if (CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) != 0) {
            how |= 0x10000;
        }
        CALL(Trigger_Hold);
        Place_Leaving = mask | leaving_before;
        for (side = 0; (int32_t)side < 2; side++) {
            uint32_t player = (Duel_Phase & 1) ^ side;
            int32_t offset = 0;
            bit_index = (int32_t)(player << 4);
            slot = 0;
            for (;;) {
                uint32_t bit = 1u << (bit_index & 31);
                if (mask & bit) {
                    uint32_t card_word = (uint32_t)*(uint16_t *)(ADDR(Place_Card) + offset + (player & 1) * 0xd44) & 0xfff;
                    int32_t is_fusion = (int32_t)CALL(Card_IsFusion, card_word);
                    int32_t destination = kind;
                    uint32_t flags;
                    if (is_fusion != 0 && (kind == KIND_AMAZONESS_PALADIN || kind == KIND_CYBER_DINOSAUR)) {
                        destination = KIND_TYHONE;
                    }
                    Place_Leaving = Place_Leaving & ~bit;
                    flags = card[1];
                    CALL(Place_SendCard, player, slot, destination,
                               (uint32_t)((((flags >> 14) & 1) ^ (flags & 1)) != player) + how,
                               (uint32_t)*card);
                }
                slot++;
                offset += 0x90;
                bit_index++;
                if (offset > 0x5a0) break;
            }
        }
        CALL(Trigger_Release);
    }
    return Place_Leaving ^ leaving_before;
}
