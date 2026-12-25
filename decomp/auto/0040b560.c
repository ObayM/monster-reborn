#include "../decomp.h"

/* sets or clears a bit in a coordinate-indexed dword grid and clears a flag bit in the global state */
GAME_FN(0x40b560, CDECLCALL, uint32_t, Command_ChangePlaceFlag, (void)) {
    uint32_t lo = Event_Current & 0xffffu;
    uint32_t coord = Event_Arg1;
    uint32_t shift = Event_Arg2 & 0xffffu;
    uint32_t i = (lo >> 15) & 1u;
    uint32_t bit = 1u << (shift & 31u);
    uint32_t *p = ((uint32_t *)0xa55e00) + coord * 0x24u + i * 0x351u;

    if (Event_Arg3 != 0) {
        *p |= bit;
    } else {
        *p &= ~bit;
    }

    Command_State &= 0xffffbfffu;
    return Command_State;
}
