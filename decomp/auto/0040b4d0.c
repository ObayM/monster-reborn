#include "../decomp.h"

/* sets or clears a bit in a per-slot flag word (slot chosen by bit 15 of DAT_a550a0), then clears bit 14 of DAT_a558ac */
GAME_FN(0x40b4d0, CDECLCALL, void, sub_40b4d0, (void)) {
    uint32_t idx = (GAME_VAR(uint32_t, Event_Current) & 0xffff) >> 15;
    uint32_t sh = GAME_VAR(uint16_t, Event_Arg1);
    uint32_t *p;
    idx &= 1;
    p = (uint32_t *)(Player_State + idx * 0xd44);
    if (GAME_VAR(uint16_t, Event_Arg2) != 0) {
        *p = *p | (1u << (sh & 31));
    } else {
        *p = *p & ~(1u << (sh & 31));
    }
    GAME_VAR(uint32_t, Command_State) = GAME_VAR(uint32_t, Command_State) & 0xffffbfff;
}
