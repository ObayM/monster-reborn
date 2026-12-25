#include "../cards.h"

/* Raigeki: destroys all five monsters of one player */
GAME_FN(0x584cb0, CDECLCALL, uint32_t, Run_Raigeki, (Effect *effect)) {
    if (effect->negated) return (uint32_t)(uintptr_t)effect & 0xffff0000u;
    if (Ask_RunStep != 0x80u) return (uint32_t)(uintptr_t)effect & 0xffff0000u;
    uint32_t player = effect->player;
    uint32_t places = 0x1fu << ((1 - player) * 16);
    uint32_t destroyed = CALL(Field_DestroyBy, effect, places);
    return (destroyed & 0xffff0000u) | 0x7fu;
}
