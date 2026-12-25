#include "../decomp.h"

/* advances a 7-bit phase counter and kicks an update routine when it wraps; clears bit 14 of the state word if the poll returns 0 */
GAME_FN(0x407ac0, CDECLCALL, uint32_t, Command_ShowPlaceMark, (void)) {
    if ((Command_State & 0x7f) == 0) {
        uint32_t a = Event_Arg2 & 0xffff;
        uint32_t d = Event_Current & 0xffff;
        a += Event_Arg1;
        d >>= 15;
        CALL(PlaceMarks_ShowTribute, d, a);
        uint32_t v = Command_State;
        uint32_t t = ((v + 1) ^ v) & 0x7f;
        Command_State = v ^ t;
    }
    uint32_t r = CALL(PlaceMarks_IsBusy);
    if (r == 0) {
        r = Command_State & ~0x4000u;
        Command_State = r;
    }
    return r;
}
