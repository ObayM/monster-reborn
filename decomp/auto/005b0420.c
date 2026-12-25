#include "../decomp.h"

/* in a player's hand, limited cards first, then the cards the computer likes */
GAME_FN(0x5b0420, CDECLCALL, int32_t, Cpu_FindGoodCard, (uint32_t player))
{
    uint32_t side = player & 1u;
    uint32_t base = side * 0xd44u;
    const uint8_t *hand_count = (const uint8_t *)(ADDR(Player_HandCount) + base);
    const uint16_t *hand = (const uint16_t *)(ADDR(Player_Hand) + base);
    const uint16_t *kind;
    int32_t i;
    uint16_t word;
    int32_t limit;

    if (*hand_count != 0) {
        i = 0;
        do {
            word = hand[i * 2];
            limit = (int32_t)CALL(Card_GetLimit, word & 0xfffu);
            if (limit < 3)
                return i;
            i++;
        } while (i < (int32_t)*hand_count);
    }

    kind = (const uint16_t *)ADDR(Cpu_GoodCards);
    do {
        i = 0;
        if (*hand_count != 0) {
            do {
                word = hand[i * 2];
                if ((uint16_t)CALL(Card_Kind, word & 0xfffu) == *kind)
                    return i;
                i++;
            } while (i < (int32_t)*hand_count);
        }
        kind++;
    } while (kind < (const uint16_t *)0x5efb4e);

    return -1;
}
