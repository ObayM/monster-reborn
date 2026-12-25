#include "../types/duel.h"

/* Mystical Refpanel: answers the effect that was used against it */
GAME_FN(0x58e830, CDECLCALL, uint32_t, Run_MysticalRefpanel, (Effect *effect, Effect *cause))
{
    Effect *answered = effect;
    if (!effect->negated) {
        answered = cause;
        cause->targets[0] = cause->targets[0] == 0;
    }
    return (uint32_t)answered & 0xffff0000u;
}
