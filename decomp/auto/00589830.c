#include "../types/duel.h"

GAME_FN(0x589830, CDECLCALL, uint32_t, Run_HeavyStorm, (Effect *effect)) {
    if (effect->negated || Ask_RunStep != 0x80)
        return (uint32_t)(uintptr_t)effect & 0xffff0000u;
    return (CALL(Field_DestroyBy, effect, 0x7e007e0) & 0xffff0000u) | 0x7fu;
}
