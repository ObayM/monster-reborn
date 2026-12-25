#include "../decomp.h"

/* updates a timed state and refreshes a status flag */
GAME_FN(0x407b70, CDECLCALL, uint32_t, Command_UpdatePlaceMark, (void)) {
    uint32_t result;

    if ((Command_State & 0x7fu) == 0) {
        uint32_t a4 = Event_Arg2;
        uint32_t a0 = Event_Current;
        uint32_t a2 = Event_Arg1;

        CALL(PlaceMarks_Release, (a0 & 0xffffu) >> 0xf, a2, a4 & 0xffffu);

        uint32_t old = Command_State;
        Command_State = old ^ (((old + 1u) ^ old) & 0x7fu);
    }

    result = CALL(PlaceMarks_IsBusy);
    if (result == 0) {
        uint32_t v = Command_State & 0xffffbfffu;
        Command_State = v;
        result = v;
    }

    return result;
}
