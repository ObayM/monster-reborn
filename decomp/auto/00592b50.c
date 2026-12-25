#include "../types/duel.h"

GAME_FN(0x592b50, CDECLCALL, uint32_t, Effect_HasTarget,
        (const Effect *effect, uint32_t low, uint32_t high)) {
    if (effect->target_count == 0)
        return 0;
    uint32_t target = ((high & 0xff) << 8) | (low & 0xff);
    for (uint32_t i = 0; i < effect->target_count; i++) {
        if (CALL(Effect_GetTarget, effect, i) == target)
            return 1;
    }
    return 0;
}
