#include "../decomp.h"

/* sets or clears a bit in a global bitmask depending on a flag, and clears bit 14 of another flag word */
GAME_FN(0x40b470, CDECLCALL, void, Command_ChangeDuelFlag, (void)) {
    uint32_t bit = Event_Arg1;
    if (GAME_VAR(uint16_t, ADDR(Event_Arg2)) != 0) {
        uint32_t mask = Duel_Flags | (1u << (bit & 31));
        uint32_t flags = Command_State & ~0x4000u;
        Duel_Flags = mask;
        Command_State = flags;
        return;
    }
    Command_State = Command_State & ~0x4000u;
    Duel_Flags = Duel_Flags & ~(1u << (bit & 31));
}
