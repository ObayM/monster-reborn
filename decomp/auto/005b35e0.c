#include "../types/duel.h"

/* like Cpu_UseBeforeLost, but on the other player's cards */
GAME_FN(0x5b35e0, CDECLCALL, uint32_t, Cpu_UseBeforeLostOnOpponent, (Effect *mine, const Effect *played)) {
    if (played == NULL)
        return 0;
    if (CALL(Effect_CountTargetsOf, mine, 1 - mine->player) == 0)
        return 0;
    return CALL(Cpu_IsAboutToLose, mine, played);
}
