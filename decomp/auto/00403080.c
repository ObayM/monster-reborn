#include "../types/anim.h"

/* the busy flag of an effect on the animation list */
GAME_FN(0x403080, THISCALL, uint8_t, Effect_IsBusy, (uint8_t *effect)) {
    return FIELD(uint8_t, effect, EFFECT_IS_BUSY);
}
