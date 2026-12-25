#include "../types/duel.h"

/* on its own monsters */
GAME_FN(0x5b35a0, CDECLCALL, uint32_t, Cpu_UseBeforeLost, (Effect *mine, const Effect *played)) {
    if (played == NULL)
        return 0;
    if (CALL(Effect_CountTargetsOf, mine, mine->player) == 0)
        return 0;
    return CALL(Cpu_IsAboutToLose, mine, played);
}
