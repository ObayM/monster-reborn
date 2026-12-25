#include "../decomp.h"

/* sets flag 0x200 of a card on the table or in battle and ends the command */
GAME_FN(0x573cf0, CDECLCALL, uint32_t, Command_573cf0, (void))
{
    uint32_t player = GAME_VAR(uint16_t, Event_Current) >> 15, a = GAME_VAR(uint16_t, Event_Arg1), i = a + GAME_VAR(uint16_t, Event_Arg3), chosen = GAME_VAR(uint16_t, Battle_State);
    uint8_t *card = (uint8_t *)(Place_Card + player * 0xd44 + i * 0x90);
    if (i > 10) card = (uint8_t *)(player == (chosen & 1) && a == (chosen >> 8 & 7) ? Battle_AttackerCard : 0xa578f4);
    FIELD(uint16_t, card, 6) = (FIELD(uint16_t, card, 6) & 0xfdff) | (GAME_VAR(uint8_t, Event_Arg2) & 1) << 9;
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
