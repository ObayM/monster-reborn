#include "../cards.h"

/* Counts the attack as done and moves on to the next attacker. Over the net, the player whose turn it isn't leaves the step alone */
GAME_FN(0x570f40, CDECLCALL, uint32_t, Command_NextAttack, (void))
{
    uint32_t player = PLAYER;
    uint16_t place = Event_Arg1;
    uint8_t turn = Duel_Phase;
    if (!(turn & 0x10) || !((Duel_Seats ^ turn) & 1)) {
        GAME_VAR(uint8_t, ADDR(Duel_PhaseStep)) = 0;
        GAME_VAR(uint16_t, ADDR(Duel_Phase)) = turn | BATTLE_STEP_NEXT << 8;
    }
    CALL(Monster_MarkAttacked, player, place);
    Duel_Flags &= ~2u;
    return END_COMMAND();
}
