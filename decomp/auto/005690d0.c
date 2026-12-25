#include "../types/duel.h"

/* takes the first matching card out of the deck and closes the gap behind it */
GAME_FN(0x5690d0, CDECLCALL, uint32_t, Deck_RemoveCard, (uint32_t player, Card *wanted)) {
    uint32_t offset = (player & 1) * 0xd44;
    uint16_t *counts = (uint16_t *)(ADDR(Player_HandCount) + offset);    /* hand_count and deck_count as one word */
    Card *deck = (Card *)(ADDR(Player_Deck) + offset);

    if ((*counts & 0xff00) == 0)
        return 0;

    int32_t index = 0;
    for (;;) {
        uint32_t version = CALL(Duel_GetVersion);
        int found;
        if ((int32_t)version <= 0x3e8)
            found = ((deck[index].word ^ wanted->word) & 0xfff) == 0;
        else
            found = deck[index].word == wanted->word;

        if (found) {
            /* leaves hand_count, the low byte, alone and takes one off deck_count, the high byte */
            uint32_t old_counts = *counts;
            uint32_t new_counts = (~(uint32_t)old_counts & 0xff) ^ ((old_counts & 0xff00) - 1);
            *counts = (uint16_t)new_counts;
            int32_t deck_count = (int32_t)((new_counts & 0xffff) >> 8);

            if (index < deck_count) {
                int32_t i = index;
                Card *card = deck + index;
                while (i < deck_count) {
                    CALL(Card_Copy, card, card + 1);
                    i++;
                    card++;
                    deck_count = (int32_t)(((uint32_t)*counts & 0xffff) >> 8);
                }
            }
            return 1;
        }

        index++;
        if (!(index < (int32_t)((uint32_t)*counts >> 8)))
            return 0;
    }
}
