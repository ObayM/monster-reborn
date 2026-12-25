#include "../types/events.h"

/* Draws count cards from a player's deck and runs what watches the draws */
GAME_FN(0x578860, CDECLCALL, void, Player_DrawCards, (uint32_t player, int32_t count, int32_t flag)) {
    uint32_t hand_index = GAME_VAR(uint8_t, ADDR(Player_HandCount) + (player & 1) * sizeof(Player));
    uint32_t places = ((uint32_t)(uint8_t)(1 - (uint8_t)player) << 16) | (player & 0xff);
    uint32_t has_crush_card = CALL(Player_HasMark, player, KIND_CRUSH_CARD);
    int removed_spell = 0;
    if (count == 0) return;
    if (has_crush_card != 0) {
        uint32_t crush_id = CALL(Card_FromKind, KIND_CRUSH_CARD);
        CALL(Event_ShowCard, 1 - player, crush_id);
    }
    if (count > 0) {
        uint32_t *card = (uint32_t *)(ADDR(Player_Deck) + (player & 1) * sizeof(Player));
        uint32_t side = EVENT_OF(player, 0);
        do {
            int keep = 1;
            uint32_t word;
            CALL(Event_Post, side | EVENT_DRAW, 1, 1, 0);
            word = *card;
            if ((uint16_t)CALL(Card_Kind, word & 0xfff) == KIND_PARASITE_PARACIDE &&
                CALL(Hand_IsParasite, player, card) != 0) {
                uint32_t drawn = *card;
                if (CALL(Effect_Queue, (drawn & 0xfff) | (player << 31) | 0x365f0000,
                         ((drawn >> 12) & 1) + ((drawn >> 24) & 0x7f) * 2, places) == 0) {
                    uint32_t parasites = CALL(Hand_IsParasite, player, card);
                    CALL(Event_PostFlag, player, PLACE_ITSELF, parasites - 1);
                }
            } else if (flag != 0 || has_crush_card != 0) {
                uint32_t id = *card & 0xfff;
                CALL(Event_ShowFlip, player, id);
                uint32_t kind = CALL(Card_Kind, id, hand_index, 0);
                CALL(Event_Post, side | EVENT_SHOW_HAND_CARD, kind, hand_index, 0);
                if (has_crush_card != 0 && CALL(Card_IsMonster, id) != 0 &&
                    (uint16_t)CALL(Card_Attack, id) >= 1500) {
                    CALL(Hand_DestroyCard, player, hand_index, card, 1);
                    keep = 0;
                } else if (flag != 0 && (uint16_t)CALL(Card_Type, id) == TYPE_SPELL) {
                    CALL(Hand_Remove, player, hand_index, card, 1);
                    removed_spell = 1;
                    keep = 0;
                }
            }
            if (keep) hand_index++;
            card++;
            count--;
        } while (count != 0);
    }
    {
        uint32_t place_index = PLACE_SPELL;
        uint32_t *spell_card = (uint32_t *)(ADDR(SpellPlace_Card) + ((0xffffffffu - player) & 1) * sizeof(Player));
        do {
            if ((uint16_t)CALL(Card_Kind, *spell_card & 0xfff) == KIND_APPROPRIATE) {
                uint32_t state = spell_card[0x23];
                uint32_t flags = *(uint8_t *)((uint32_t)spell_card + 6);
                if (((flags >> 1) & ~(state >> 5) & ~(state >> 1) & 1) != 0) {
                    uint32_t word = *spell_card;
                    uint32_t effect = (((place_index & 0x1f) | 0x3620) << 16) |
                                      ((((uint32_t)0 - (player + 1)) << 31) & 0xb6200000u) |
                                      (word & 0xfff);
                    CALL(Effect_Queue, effect,
                         ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2,
                         places);
                }
            }
            place_index++;
            spell_card += 0x24;
        } while ((int32_t)place_index < PLACE_SPELL + 5);
    }
    CALL(Trigger_Hold);
    CALL(Field_CountSolemnWishes, player);
    if (!removed_spell) {
        CALL(Trigger_Post, Duel_Phase & 1, 0x1b, places);
    }
    CALL(Trigger_Release);
}
