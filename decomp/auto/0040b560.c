#include "../decomp.h"

/* sets or clears a bit in a coordinate-indexed dword grid and clears a flag bit in the global state */
GAME_FN(0x40b560, CDECLCALL, uint32_t, sub_40b560, (void)) {
    uint32_t lo = GAME_VAR(uint32_t, Event_Current) & 0xffffu;
    uint32_t coord = GAME_VAR(uint16_t, Event_Arg1);
    uint32_t shift = GAME_VAR(uint32_t, Event_Arg2) & 0xffffu;
    uint32_t i = (lo >> 15) & 1u;
    uint32_t bit = 1u << (shift & 31u);
    uint32_t *p = ((uint32_t *)0xa55e00) + coord * 0x24u + i * 0x351u;

    if (GAME_VAR(uint16_t, Event_Arg3) != 0) {
        *p |= bit;
    } else {
        *p &= ~bit;
    }

    GAME_VAR(uint32_t, Command_State) &= 0xffffbfffu;
    return GAME_VAR(uint32_t, Command_State);
}
