#include "../types/duel.h"

GAME_FN(0x5909a0, CDECLCALL, uint16_t, Run_TornadoBird, (Effect *effect))
{
    if (effect->negated)
        return 0;
    if (effect->target_count != 2)
        return 0;
    uint32_t mask = 0;
    int32_t index = 0;
    do {
        uint32_t target = CALL(Effect_GetTarget, effect, index);
        uint32_t present = CALL(Effect_TargetIsThere, effect, index, 0);
        if (present != 0) {
            uint32_t player = target & 1;
            uint32_t place = (target >> 8) & 0xff;
            mask |= 1u << ((place + player * 16) & 0x1f);
        }
        index++;
    } while (index < effect->target_count);
    CALL(Field_ReturnToHandBy, effect, mask);
    return 0;
}
