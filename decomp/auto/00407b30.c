#include "../cards.h"

/* adds the fusion summon mark for the event's player and place */
GAME_FN(0x407b30, CDECLCALL, uint32_t, Command_ShowFusionMark, (void)) {
    CALL(PlaceMarks_AddFusion, PLAYER, Event_Arg1, Event_Arg2 & 0xffff);
    return END_COMMAND();
}
