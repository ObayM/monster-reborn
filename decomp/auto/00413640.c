#include "../decomp.h"

/* forwards the object/allocator in ECX to the thiscall factory at DwordMap_UpperBound, stores the result through out, returns out */
GAME_FN(0x413640, THISCALL, uint32_t *, DwordMap_FindUpper, (uint32_t self, uint32_t *out, uint32_t arg))
{
    *out = CALL(DwordMap_UpperBound, self, arg);
    return out;
}
