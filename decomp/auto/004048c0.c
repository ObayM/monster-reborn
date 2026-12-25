#include "../cards.h"

/* counts the turn, hands over to the other player in the between phase, then shows the phase buttons */
GAME_FN(0x4048c0, CDECLCALL, uint32_t, Command_NextTurn, (void)) {
    DuelPhase phase;
    phase.word = DUEL.phase.word;
    phase.player ^= 1;
    phase.phase = PHASE_BETWEEN;
    int player = EVENTS.current.player;
    Duel_Turn++;
    Duel_TurnStep = 0;
    DUEL.phase.word = phase.word;
    CALL(PhaseButtons_ShowCurrent, 1 - player, 0xffffffff);
    END_COMMAND();
    return Command_State;
}
