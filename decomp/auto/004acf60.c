#include "../decomp.h"

/* forwards the incoming this pointer to a thiscall helper, stores its result through out and returns out */
GAME_FN(0x4acf60, THISCALL, uint32_t *, SurfaceSet_StoreLowerBound, (void *self, uint32_t *out, uint32_t key)) {
    *out = CALL(SurfaceSet_LowerBound, self, key);
    return out;
}
