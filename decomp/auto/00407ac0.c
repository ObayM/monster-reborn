#include "../cards.h"

/* shows the tribute mark for the event's place and moves on once the animation is done */
GAME_FN(0x407ac0, CDECLCALL, uint32_t, Command_ShowPlaceMark, (void)) {
    if (STEP == 0) {
        CALL(PlaceMarks_ShowTribute, PLAYER, (Event_Arg2 & 0xffff) + Event_Arg1);
        NEXT_STEP();
    }
    uint32_t busy = CALL(PlaceMarks_IsBusy);
    if (busy == 0) return END_COMMAND();
    return busy;
}
