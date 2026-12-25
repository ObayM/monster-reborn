#include "../decomp.h"

GAME_FN(0x570f40, CDECLCALL, uint32_t, Command_NextAttack, (void))
{
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15, place = Event_Arg1;
    uint8_t turn = Duel_Phase;
    if (!(turn & 0x10) || !((Duel_Seats ^ turn) & 1)) { Duel_PhaseStep &= 0xff00; GAME_VAR(uint16_t, ADDR(Duel_Phase)) = turn | 0xb00; }; CALL(Monster_MarkAttacked, player, place);
    Duel_Flags &= ~2u;
    return Command_State &= ~0x4000u;
}
