#include "../cards.h"

/* the place to link (low half of Event_Arg2), where the link comes from, and the link itself */
GAME_FN(0x571bc0, CDECLCALL, uint32_t, Command_AddLink, (void))
{
    CALL(Place_AddLink, GAME_VAR(uint16_t, ADDR(Event_Arg2)), Event_Arg1, Event_Arg3);
    return END_COMMAND();
}
