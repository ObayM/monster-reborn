#include "../decomp.h"

/* maps a card's id to a category value (3/2/1/0) */
GAME_FN(0x59def0, CDECLCALL, uint32_t, Card_GetCategory_59def0, (uint32_t card))
{
    uint32_t id = CALL_CDECL(0x4022e0, card) & 0xffff;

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
