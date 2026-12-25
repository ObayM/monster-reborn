#include "../cards.h"

/* sets or clears a bit of a place's state (Event_Arg1 the place, Event_Arg2 the flag), and ends the command */
GAME_FN(0x40b560, CDECLCALL, uint32_t, Command_ChangePlaceFlag, (void)) {
    /* the states of all places form one grid of dwords at Place_State: 0x24 dwords (0x90 bytes) per
     * place, 0x351 dwords (0xd44 bytes) per player, whose number is bit 15 of Event_Current */
    uint32_t word = Event_Current & 0xffffu;
    uint32_t place = Event_Arg1;
    uint32_t flag = Event_Arg2 & 0xffffu;
    uint32_t player = (word >> 15) & 1u;
    uint32_t bit = 1u << (flag & 31u);
    uint32_t *state = ((uint32_t *)ADDR(Place_State)) + place * 0x24u + player * 0x351u;
    if (Event_Arg3 != 0) {
        *state |= bit;
    } else {
        *state &= ~bit;
    }
    END_COMMAND();
    return Command_State;
}
