#include "../decomp.h"

/* forwards bit 15 of the low word and the high word of Event_Current to 0x486ca0, then clears bit 14 of Command_State */
GAME_FN(0x407a90, CDECLCALL, void, sub_407a90, (void)) {
    uint32_t low = GAME_VAR(uint32_t, Event_Current) & 0xffff;
    uint32_t bit = low >> 15;
    uint32_t hi = (uint32_t)GAME_VAR(uint16_t, Event_Arg1);
    CALL(sub_486ca0, bit, hi);
    uint32_t v = GAME_VAR(uint32_t, Command_State);
    v &= ~0x4000u;
    GAME_VAR(uint32_t, Command_State) = v;
}
