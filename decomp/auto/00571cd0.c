#include "../decomp.h"

/* sets or adds to the field at 8 of a card on the table and ends the command */
GAME_FN(0x571cd0, CDECLCALL, uint32_t, Command_571cd0, (void))
{
    uint16_t *bonus = (uint16_t *)(Place_Value + (GAME_VAR(uint16_t, Event_Current) >> 15) * 0xd44 + GAME_VAR(uint8_t, 0xa550a2) * 0x90);
    *bonus = (GAME_VAR(uint16_t, 0xa550a6) ? *bonus : 0) + GAME_VAR(uint16_t, 0xa550a4);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
