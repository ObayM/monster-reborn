#include "../decomp.h"

/* forwards bit 15 of the low word and the high word of Event_Current to PlaceMarks_AddHeldTribute, then clears bit 14 of Command_State */
GAME_FN(0x407a90, CDECLCALL, void, Command_AddPlaceMark, (void)) {
    uint32_t low = Event_Current & 0xffff;
    uint32_t bit = low >> 15;
    uint32_t hi = (uint32_t)Event_Arg1;
    CALL(PlaceMarks_AddHeldTribute, bit, hi);
    uint32_t v = Command_State;
    v &= ~0x4000u;
    Command_State = v;
}
