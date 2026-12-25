#include "../decomp.h"

GAME_FN(0x413640, THISCALL, uint32_t *, DwordMap_FindUpper, (uint32_t *self, uint32_t *out, uint32_t *key))
{
    *out = CALL(DwordMap_UpperBound, self, key);
    return out;
}
