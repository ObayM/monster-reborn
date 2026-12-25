#include "../types/duel.h"

/* Token cards (Insect Monster to Slime, kinds 0x780 to 0x783) never reach the graveyard */
GAME_FN(0x56c590, CDECLCALL, void, Grave_AddCard, (uint32_t *card_word)) {
    Card card;
    card.word = *card_word;
    if (card.id == 0)
        return;

    Player *player = PLAYER_OF(card.owner);
    Card *slot = &player->grave[player->grave_count];
    if ((uint16_t)CALL(Card_Kind, card.id) < KIND_INSECT_MONSTER_TOKEN ||
        (uint16_t)CALL(Card_Kind, *card_word & 0xfff) > KIND_SLIME_TOKEN) {
        CALL(Card_Copy, slot, card_word);
        /* the byte above the count belongs to the next field and goes back unchanged */
        uint16_t counts = *(uint16_t *)&player->grave_count;
        *(uint16_t *)&player->grave_count = (uint16_t)((counts & 0xff00) | ((counts + 1) & 0xff));
    }
}
