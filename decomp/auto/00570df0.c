#include "../decomp.h"

GAME_FN(0x570df0, CDECLCALL, uint32_t, Command_EndBattle, (void))
{
    uint32_t card = Event_Arg1;
    uint8_t turn = Duel_Phase;
    if (!(turn & 0x10) || !((Duel_Seats ^ turn) & 1)) { Player_Attackers = 0; GAME_VAR(uint16_t, 0xa56ab2) = 0; if (card) { uint32_t id = CALL(Card_FromKind, 0x246); CALL(Place_RemoveMarksFrom, 0xb00 | (Duel_Phase & 1), id, 1); } Duel_PhaseStep &= 0xff00; GAME_VAR(uint16_t, ADDR(Duel_Phase)) = Duel_Phase | 0xc00; }
    Duel_Flags &= ~3u;
    return Command_State &= ~0x4000u;
}
