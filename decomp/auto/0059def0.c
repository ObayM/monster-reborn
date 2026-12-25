#include "../decomp.h"

/* how many monsters from the graveyard this one takes to be summoned */
GAME_FN(0x59def0, CDECLCALL, uint32_t, Card_GraveSummonCost, (uint32_t card))
{
    uint32_t id = CALL(Card_Kind, card) & 0xffff;

    switch (id) {
    case 0x5ea:
        return 3;
    case 0x5eb:
        return 2;
    case 0x5ec:
    case 0x5ed:
    case 0x5ee:
    case 0x5ef:
        return 1;
    default:
        return 0;
    }
}
