#include "../decomp.h"

/* sets or clears a bit in a global bitmask depending on a flag, and clears bit 14 of another flag word */
GAME_FN(0x40b470, CDECLCALL, void, sub_40b470, (void)) {
    uint32_t bit = GAME_VAR(uint16_t, Event_Arg1);
    if (GAME_VAR(uint16_t, Event_Arg2) != 0) {
        uint32_t mask = GAME_VAR(uint32_t, Duel_Flags) | (1u << (bit & 31));
        uint32_t flags = GAME_VAR(uint32_t, Command_State) & ~0x4000u;
        GAME_VAR(uint32_t, Duel_Flags) = mask;
        GAME_VAR(uint32_t, Command_State) = flags;
        return;
    }
    GAME_VAR(uint32_t, Command_State) = GAME_VAR(uint32_t, Command_State) & ~0x4000u;
    GAME_VAR(uint32_t, Duel_Flags) = GAME_VAR(uint32_t, Duel_Flags) & ~(1u << (bit & 31));
}
