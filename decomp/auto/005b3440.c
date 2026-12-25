#include "../types/duel.h"

GAME_FN(0x5b3440, CDECLCALL, uint32_t, Cpu_WantsToNegateTrap, (const Effect *effect, const Effect *target)) {
    if (target == NULL) {
        return 0;
    }
    if ((uint16_t)CALL(Card_Type, target->id) != TYPE_TRAP) {
        return 0;
    }
    return CALL(Cpu_WantsToNegate, effect, target);
}
