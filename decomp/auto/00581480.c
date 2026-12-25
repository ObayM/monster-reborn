#include "../types/duel.h"

/* Light of Intervention stops it, and two cards have to be discarded */
GAME_FN(0x581480, CDECLCALL, uint32_t, CanUse_DarknessApproaches, (Effect *effect, uint32_t cause, uint32_t has_target)) {
    if (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) != 0)
        return 0;

    uint32_t target = has_target != 0 ? effect->id : 0;
    return CALL(Hand_HasEnough, effect->player, 2, target, 0, 0) != 0;
}
