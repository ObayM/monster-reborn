#include "../types/duel.h"

/* Premature Burial costs 800 life points on top of what Call of the Haunted needs */
GAME_FN(0x581c90, CDECLCALL, uint32_t, CanUse_PrematureBurial, (Effect *effect, uint32_t arg2, uint32_t arg3)) {
    if (PLAYER_OF(effect->player)->life <= 800) return 0;
    return CALL(CanUse_CallOfTheHaunted, effect, arg2, arg3);
}
