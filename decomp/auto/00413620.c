#include "../decomp.h"

/* forwards its this-pointer to the converter at DwordMap_LowerBound, stores the result through out, and returns out */
GAME_FN(0x413620, THISCALL, uint32_t *, DwordMap_FindLower, (uint32_t self, uint32_t *out, uint32_t arg))
{
    *out = CALL(DwordMap_LowerBound, self, arg);
    return out;
}
