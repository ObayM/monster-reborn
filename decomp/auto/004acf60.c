#include "../decomp.h"

/* forwards the incoming this pointer to a thiscall helper, stores its result through out and returns out */
GAME_FN(0x4acf60, THISCALL, uint32_t *, sub_4acf60, (void *self, uint32_t *out, uint32_t arg)) {
    uint32_t u = CALL(Map_LowerBound_4ad040, self, arg);
    *out = u;
    return out;
}
