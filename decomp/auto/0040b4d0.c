#include "../cards.h"

/* turns one of a player's flag bits on or off as the event asks, and ends the command */
GAME_FN(0x40b4d0, CDECLCALL, void, Command_ChangePlayerFlag, (void)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t flag = Event_Arg1;
    uint32_t *state;

    player &= 1;
    /* the flag word of the player's own place: Player_State for player 0, 0xd44 bytes on for player 1 */
    state = (uint32_t *)(ADDR(Player_State) + player * 0xd44);
    if (GAME_VAR(uint16_t, ADDR(Event_Arg2)) != 0) {
        *state = *state | (1u << (flag & 31));
    } else {
        *state = *state & ~(1u << (flag & 31));
    }
    END_COMMAND();
}
