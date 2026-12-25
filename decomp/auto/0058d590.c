#include "../types/events.h"

/* Negates the effect it answers and destroys its card */
GAME_FN(0x58d590, CDECLCALL, uint16_t, Run_HornOfHeaven, (Effect *effect)) {
    if (!effect->negated) {
        uint32_t target = effect->value;
        CALL(Event_Post, ((target & 0xff01) << 7) | EVENT_NEGATE_PLACE, (target >> 9) & 0xf, 1, 0);
        target = effect->value;
        CALL(Place_DestroyNegated, effect, (target >> 8) & 1, (target >> 9) & 0xf);
    }
    return 0;
}
