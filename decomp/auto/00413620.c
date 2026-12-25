#include "../decomp.h"

GAME_FN(0x413620, THISCALL, uint32_t *, DwordMap_FindLower, (uint32_t *self, uint32_t *out, uint32_t *key))
{
    *out = CALL(DwordMap_LowerBound, self, key);
    return out;
}
