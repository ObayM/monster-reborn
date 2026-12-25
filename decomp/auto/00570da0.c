#include "../decomp.h"

GAME_FN(0x570da0, CDECLCALL, void, Command_MarkAttacked, (void)) {
    uint32_t low = Event_Current & 0xffff;
    uint32_t bit = low >> 15;
    uint32_t hi = (uint32_t)Event_Arg1;
    CALL(Monster_MarkAttacked, bit, hi);
    uint32_t v = Command_State;
    v &= ~0x4000u;
    Command_State = v;
}
