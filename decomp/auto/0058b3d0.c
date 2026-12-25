#include "../types/duel.h"

/* only the second part of the effect revives the card for both players */
GAME_FN(0x58b3d0, CDECLCALL, uint16_t, Run_SpearCretin, (Effect *effect, uint32_t flag))
{
    if (effect->part != 2) return 0;
    return CALL(Run_ReviveForBoth, effect, flag);
}
