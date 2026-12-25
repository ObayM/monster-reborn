#include "../types/events.h"

/* Discards cards from the top of a deck; with Dark Magician of Chaos on the table they are banished instead. */
GAME_FN(0x578bb0, CDECLCALL, void, Deck_DiscardTop, (uint32_t player, uint32_t wanted, uint32_t to_grave)) {
    Player *self = PLAYER_OF(player);
    int32_t count = (int32_t)wanted;
    if (count >= self->deck_count) {
        count = self->deck_count;
    }
    if (CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) != 0) {
        CALL(Deck_BanishTop, player, (uint32_t)count);
        return;
    }
    CALL(Event_Post, EVENT_OF(player, EVENT_DISCARD_DECK), (uint32_t)count, 0, to_grave);
    int32_t other_count = 0;
    Card *card = self->deck;
    for (int32_t i = 0; i < count; i++) {
        other_count += card->owner ^ player;
        uint16_t kind = (uint16_t)CALL(Card_Kind, card->word & 0xfff);
        if (kind == KIND_SWORD_OF_DEEP_SEATED || kind == KIND_BEAST_OF_GILFER
            || kind == KIND_WINGED_SAGE_FALCOS || (kind == KIND_WULF_LIGHTSWORN_BEAST && to_grave != 0)) {
            uint32_t word = card->word;
            CALL(Effect_Queue, (word & 0xfff) | (player << 31) | 0x3a4e0000, Card_Serial(word), 0);
        }
        card++;
    }
    count -= other_count;
    CALL(Field_CountCoffinSeller, player, (uint32_t)count);
    CALL(Field_CountCoffinSeller, 1 - player, (uint32_t)other_count);
    CALL(Trigger_Post, DUEL.phase.player, 0x1d, 0);
}
