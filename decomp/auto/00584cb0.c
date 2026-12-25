#include "../types/duel.h"

/* Raigeki: destroys all five monsters of one player */
GAME_FN(0x584cb0, CDECLCALL, uint32_t, Run_Raigeki, (Effect *effect))
{
    if (effect->negated || Ask_RunStep != 0x80)
        return (uint32_t)(uintptr_t)effect & 0xffff0000u;

    uint32_t target = 1 - effect->player;
    uint32_t destroyed = CALL(Field_DestroyBy, effect, 0x1f << (target * 16));
    return (destroyed & 0xffff0000u) | 0x7fu;
}
