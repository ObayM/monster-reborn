#include "../decomp.h"

/* object lookup by id: stores the result through out and returns out; forwards this (ECX) to the callee */
GAME_FN(0x55fbd0, THISCALL, uint32_t *, LookupStore_55fbd0, (void *self, uint32_t *out, uint32_t id)) {
    *out = CALL(Map_LowerBound_55fcd0, self, id);
    return out;
}
