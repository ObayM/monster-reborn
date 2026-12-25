#include "../cards.h"

/* releases the mark on the event's place and moves on once the animation is done */
GAME_FN(0x407b70, CDECLCALL, uint32_t, Command_UpdatePlaceMark, (void)) {
    if (STEP == 0) {
        CALL(PlaceMarks_Release, PLAYER, Event_Arg1, Event_Arg2 & 0xffff);
        NEXT_STEP();
    }
    uint32_t busy = CALL(PlaceMarks_IsBusy);
    if (busy == 0) return END_COMMAND();
    return busy;
}
