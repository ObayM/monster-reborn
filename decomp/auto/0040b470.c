#include "../cards.h"

/* sets or clears a bit in Duel_Flags depending on a flag, and clears bit 14 of Command_State */
GAME_FN(0x40b470, CDECLCALL, void, Command_ChangeDuelFlag, (void)) {
    uint32_t bit = Event_Arg1;
    if ((uint16_t)Event_Arg2 != 0) {
        uint32_t mask = 1u << bit;
        uint32_t state = Command_State & ~0x4000u;
        Duel_Flags |= mask;
        Command_State = state;
        return;
    }
    END_COMMAND();
    Duel_Flags &= ~(1u << bit);
}
