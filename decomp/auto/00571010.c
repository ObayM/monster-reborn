#include "../cards.h"

GAME_FN(0x571010, CDECLCALL, uint32_t, Command_AddToGrave, (void))
{
    uint32_t card = card_arg(1);
    if (card & 0xfff)
        CALL(Grave_AddCard, &card);
    return END_COMMAND();
}
