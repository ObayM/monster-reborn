#include "../decomp.h"

/* forwards its this-pointer to the converter at Map_LowerBound_4137f0, stores the result through out, and returns out */
GAME_FN(0x413620, THISCALL, uint32_t *, sub_413620, (uint32_t self, uint32_t *out, uint32_t arg))
{
    *out = CALL(Map_LowerBound_4137f0, self, arg);
    return out;
}
