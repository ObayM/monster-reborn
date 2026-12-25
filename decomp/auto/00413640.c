#include "../decomp.h"

/* forwards the object/allocator in ECX to the thiscall factory at Map_UpperBound_413840, stores the result through out, returns out */
GAME_FN(0x413640, THISCALL, uint32_t *, sub_413640, (uint32_t self, uint32_t *out, uint32_t arg))
{
    *out = CALL(Map_UpperBound_413840, self, arg);
    return out;
}
