#include "../decomp.h"

/* how many cards of one kind a player still has in the deck */
GAME_FN(0x569300, CDECLCALL, uint32_t, Deck_CountKind, (uint32_t player, uint32_t kind)) {
    uint32_t offset = (player & 1) * 0xd44;
    /* the word over hand_count: the high byte is the deck's card count */
    uint16_t header = *(uint16_t *)(ADDR(Player_HandCount) + offset);
    uint32_t count = 0;
    if ((header & 0xff00) != 0) {
        uint32_t deck = ADDR(Player_Deck) + offset;
        uint32_t i = 0;
        do {
            uint32_t id = *(uint16_t *)deck & 0xfff;
            if ((uint16_t)CALL(Card_Kind, id) == (uint16_t)kind)
                count++;
            i++;
            deck += 4;
        } while ((int32_t)i < (int32_t)(*(uint16_t *)(ADDR(Player_HandCount) + offset) >> 8));
    }
    return count;
}
