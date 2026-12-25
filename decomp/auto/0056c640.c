#include "../types/duel.h"

/* Token cards (Insect Monster to Slime, kinds 0x780 to 0x783) never get banished */
GAME_FN(0x56c640, CDECLCALL, void, Banished_AddCard, (uint32_t *card_word, uint32_t how)) {
    Card card;
    card.word = *card_word;
    if (card.id == 0)
        return;

    Player *player = PLAYER_OF(card.owner);
    Card *slot = &player->banished[player->banished_count];
    uint16_t *how_slot = &player->banished_how[player->banished_count];
    if ((uint16_t)CALL(Card_Kind, card.id) >= KIND_INSECT_MONSTER_TOKEN &&
        (uint16_t)CALL(Card_Kind, *card_word & 0xfff) <= KIND_SLIME_TOKEN)
        return;

    CALL(Card_Copy, slot, card_word);
    *how_slot = (uint16_t)how;
    /* the byte above the count belongs to the next field and goes back unchanged */
    uint16_t counts = *(uint16_t *)&player->banished_count;
    *(uint16_t *)&player->banished_count = (uint16_t)((counts & 0xff00) | ((counts + 1) & 0xff));
}
