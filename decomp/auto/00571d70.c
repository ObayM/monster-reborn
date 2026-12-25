#include "../cards.h"

/* puts a number of turn marks on the card in the place */
GAME_FN(0x571d70, CDECLCALL, uint32_t, Command_SetCounter, (void))
{
    Place *place = PLACE_OF(PLAYER, ARG(1));
    if (place->card.id) place->turns = GAME_VAR(uint8_t, ADDR(Event_Arg2));
    return END_COMMAND();
}
