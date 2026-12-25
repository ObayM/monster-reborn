#include "../types/duel.h"

/* puts any word down as the next target */
GAME_FN(0x592a50, CDECLCALL, void, Effect_PushTarget, (Effect *effect, uint32_t target)) {
    if (!effect)
        return;
    effect->targets[effect->target_count] = (uint16_t)target;
    effect->target_count++;
}
