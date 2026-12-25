#include "../decomp.h"

/* object lookup by id: stores the result through out and returns out; forwards this (ECX) to the callee */
GAME_FN(0x55fbd0, THISCALL, uint32_t *, SoundSet_StoreLowerBound, (void *self, uint32_t *out, uint32_t id)) {
    *out = CALL(SoundSet_LowerBound, self, id);
    return out;
}
