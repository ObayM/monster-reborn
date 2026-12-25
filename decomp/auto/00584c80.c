#include "../types/duel.h"

/* wipes every monster from the field, both players' five places at once */
GAME_FN(0x584c80, CDECLCALL, uint32_t, Run_DestroyAllMonsters, (Effect *effect))
{
    if (effect->negated || Ask_RunStep != 0x80)
        return (uint32_t)(uintptr_t)effect & 0xffff0000u;

    uint32_t destroyed = CALL(Field_DestroyBy, effect, 0x1f001f);
    return (destroyed & 0xffff0000u) | 0x7fu;
}
