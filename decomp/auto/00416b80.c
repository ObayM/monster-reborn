#include "../types/bust_up.h"

/* one step of the reaction lasts a 33rd of the effect's length, at least 32 milliseconds */
GAME_FN(0x416b80, THISCALL, int32_t, BustUpReaction_GetStepTime, (BustUpReaction *self)) {
    int32_t step = (int32_t)CALL(Audio_GetEffectLength, self->sound);
    step /= 33;
    if (step < 1) {
        step = 32;
    }
    return step;
}
