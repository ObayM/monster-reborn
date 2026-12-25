#include "../types/events.h"

/* Chain Destruction: every card with the same name as the target is destroyed out of the deck,
 * the fusion pile and the hand, then the deck is shuffled */
GAME_FN(0x58cfd0, CDECLCALL, uint16_t, Run_ChainDestruction, (Effect *effect)) {
    uint32_t target = CALL(Effect_GetTarget, effect, 0) & 0xff;
    uint32_t name = effect->targets[1];

    if (effect->negated)
        return 0;

    uint32_t part = Ask_RunStep - 0x7d;
    if (part > 3)
        return 0;

    switch (part) {
    case 0:
        if (CALL(Card_IsFusion, name) == 0) {
            /* EVENT_OF(target, EVENT_WAIT / EVENT_SHUFFLE_DECK) */
            uint32_t flag = target != 0 ? 0x8000u : 0u;
            CALL(Event_Post, (flag & 0xffffff00u) | EVENT_WAIT, 10, 0, 0);
            CALL(Event_Post, flag | EVENT_SHUFFLE_DECK, 0, 0, 0);
        }
        return 0x78;

    case 1: {
        /* the piles are scanned from the top down, so destroying a card keeps the indices below valid */
        uint32_t owner = target & 1;
        /* the word over Player_HandCount ends in deck_count */
        int32_t index = (int32_t)(*(const uint16_t *)(ADDR(Player_HandCount) + owner * 0xd44u) >> 8) - 1;
        if (index >= 0) {
            uint8_t *card = (uint8_t *)(ADDR(Player_Deck) + owner * 0xd44u + (uint32_t)index * 4u);
            do {
                if (CALL(Card_SameName, *(const uint16_t *)card & 0xfff, name) != 0)
                    CALL(Deck_DestroyCard, target, index, target != (FIELD(uint8_t, effect, 2) & 1));
                index--;
                card -= 4;
            } while (index >= 0);
        }

        /* the word over Player_GraveCount ends in fusion_count */
        index = (int32_t)(*(const uint16_t *)(ADDR(Player_GraveCount) + owner * 0xd44u) >> 8) - 1;
        if (index >= 0) {
            uint8_t *card = (uint8_t *)(ADDR(Player_Fusion) + owner * 0xd44u + (uint32_t)index * 4u);
            do {
                if (CALL(Card_SameName, *(const uint16_t *)card & 0xfff, name) != 0)
                    CALL(Fusion_DestroyCard, target, index, target != (FIELD(uint8_t, effect, 2) & 1));
                index--;
                card -= 4;
            } while (index >= 0);
        }
        return 0x7d;
    }

    default: {
        uint32_t owner = target & 1;
        int32_t index = (int32_t)*(const uint8_t *)(ADDR(Player_HandCount) + owner * 0xd44u) - 1;
        if (index >= 0) {
            uint8_t *card = (uint8_t *)(ADDR(Player_Hand) + owner * 0xd44u + (uint32_t)index * 4u);
            do {
                if (CALL(Card_SameName, *(const uint16_t *)card & 0xfff, name) != 0) {
                    uint32_t on_table = CALL(Card_At, target, PLACE_HAND, index);
                    CALL(Hand_DestroyCard, target, index, on_table, target != (FIELD(uint8_t, effect, 2) & 1));
                }
                index--;
                card -= 4;
            } while (index >= 0);
        }
        return 0x7e;
    }
    }
}
