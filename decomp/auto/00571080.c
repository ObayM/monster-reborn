#include "../cards.h"

GAME_FN(0x571080, CDECLCALL, uint32_t, Command_AddToBanished, (void))
{
    uint32_t card = card_arg(1);
    if (card & 0xfff)
        CALL(Banished_AddCard, &card, 0);
    return END_COMMAND();
}
