#include "../types/duel.h"

/* Warrior Elimination and the like */
GAME_FN(0x5b5b80, CDECLCALL, int32_t, Cpu_WantsRaceKiller, (Effect *effect)) {
    return CALL(Effect_CountTargetsOf, effect, effect->player) == 0;
}
