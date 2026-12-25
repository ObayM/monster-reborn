#include "../cards.h"

/* the place and the player (top bit of Event_Current), the link's index (high half of Event_Arg1) and the link */
GAME_FN(0x571bf0, CDECLCALL, uint32_t, Command_SetLink, (void))
{
    uint32_t place = Event_Arg1;
    CALL(Place_SetLink, (place & 0xff) << 8 | GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15, place >> 8,
         GAME_VAR(uint16_t, ADDR(Event_Arg2)), Event_Arg3);
    return END_COMMAND();
}
