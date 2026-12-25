#include "../types/screen_effect.h"

/* advances the fusion animation by four ticks */
GAME_FN(0x4524e0, THISCALL, void, FusionEffect_Update, (FusionEffect *self)) {
    self->frame += 4;
}
