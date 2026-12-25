#include "../types/duel.h"

/* copies the first card of the player's deck with this id into a card */
GAME_FN(0x568fa0, CDECLCALL, uint32_t, Deck_GetCard, (uint32_t player, uint32_t id, Card *into)) {
    uint32_t i = 0;
    uint32_t off = (player & 1) ? sizeof(Player) : 0;       /* the second player's data begins 0xd44 bytes further */
    uint32_t count = *(uint16_t *)(ADDR(Player_HandCount) + off) >> 8;   /* the player's deck_count */
    Card *card = (Card *)(ADDR(Player_Deck) + off);                 /* the player's deck */

    if (count != 0) {
        uint32_t target = id & 0xffff;
        do {
            if (card->id == target) {
                CALL(Card_Copy, into, card);
                return 1;
            }
            i++;
            card++;
        } while ((int32_t)i < (int32_t)count);
    }
    return 0;
}
