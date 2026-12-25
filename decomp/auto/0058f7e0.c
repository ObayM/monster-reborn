#include "../types/duel.h"

/* Bite Shoes: changes the position of the monster its card is equipped to */
GAME_FN(0x58f7e0, CDECLCALL, uint32_t, Run_BiteShoes, (Effect *effect))
{
    if (CALL(Effect_TargetIsThere, effect, 0, NULL) == 0) return 0;
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    uint32_t result = CALL(Effect_SwitchPosition, effect, target & 0xff, (target >> 8) & 0xff, 0, 0);
    return result & 0xffff0000;
}
