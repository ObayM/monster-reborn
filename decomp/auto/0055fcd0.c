#include "../decomp.h"

/* std::map-style lower_bound on a red-black tree keyed by uint32, taking a scoped lock guard on the stack */
GAME_FN(0x55fcd0, THISCALL, uint32_t *, Map_LowerBound_55fcd0, (uint32_t *self, uint32_t *key)) {
    uint32_t guard;
    uint32_t *result;
    uint32_t *node;
    uint32_t *sentinel;

    CALL(CritSec_Enter, &guard);
    result = (uint32_t *)self[1];
    node = (uint32_t *)result[1];
    sentinel = GAME_VAR(uint32_t *, 0xa53708);
    if (node != sentinel) {
        do {
            if (node[3] < *key) {
                node = (uint32_t *)node[2];
            } else {
                result = node;
                node = (uint32_t *)node[0];
            }
        } while (node != sentinel);
    }
    CALL_THIS(AT_sub_5c1ec9, &guard);
    return result;
}
