#include "../decomp.h"

/* marks the last entry of the chain and ends the command */
GAME_FN(0x573bd0, CDECLCALL, uint32_t, Command_573bd0, (void))
{
    uint8_t turn = GAME_VAR(uint8_t, Duel_Phase);
    uint32_t n = GAME_VAR(uint16_t, Chain_Count);
    if ((!(turn & 0x10) || !((GAME_VAR(uint8_t, Duel_Seats) ^ turn) & 1)) && n > 1) { uint8_t *e = (uint8_t *)(0xa55b18 + n * 20); e[4] |= 4; if (GAME_VAR(uint16_t, Event_Arg1)) FIELD(uint16_t, e, 4) |= 8; }; return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
