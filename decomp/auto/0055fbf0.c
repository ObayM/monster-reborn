#include "../decomp.h"

/* forwards the hidden this pointer to a thiscall factory/getter and stores its result through the out parameter */
GAME_FN(0x55fbf0, THISCALL, uint32_t *, sub_55fbf0, (void *self, uint32_t *out, uint32_t id)) {
    *out = CALL(Map_LowerBound_55fd20, self, id);
    return out;
}
