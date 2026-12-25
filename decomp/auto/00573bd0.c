#include "../decomp.h"

GAME_FN(0x573bd0, CDECLCALL, uint32_t, Command_NegateLastChainLink, (void))
{
    uint8_t turn = Duel_Phase;
    uint32_t n = Chain_Count;
    if ((!(turn & 0x10) || !((Duel_Seats ^ turn) & 1)) && n > 1) { uint8_t *e = (uint8_t *)(ADDR(Chain_LinkStack) + n * 20); e[4] |= 4; if (Event_Arg1) FIELD(uint16_t, e, 4) |= 8; }; return Command_State &= ~0x4000u;
}
