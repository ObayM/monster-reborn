#include "../types/duel.h"

/* looks through a player's graveyard from the newest card down for one with the given id and copies it out */
GAME_FN(0x56cac0, CDECLCALL, uint32_t, Grave_GetCard, (uint32_t player, uint32_t card, Card *out)) {
    uint32_t side = player & 1;
    uint8_t count = *(uint8_t *)(ADDR(Player_GraveCount) + side * 0xd44);
    int32_t i = (int32_t)count - 1;

    if (i >= 0) {
        Card *p = (Card *)(ADDR(Player_Grave) + 4 * ((uint32_t)i + side * 0x351));
        while (i >= 0) {
            if ((p->word & 0xfff) == (card & 0xffff)) {
                CALL(Card_Copy, out, p);
                return 1;
            }
            --i;
            --p;
        }
    }
    return 0;
}
