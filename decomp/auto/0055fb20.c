#include "../decomp.h"

/* std::map/set iterator operator++ (in-order successor); nodes hold left, parent, right at 0/4/8 */
GAME_FN(0x55fb20, THISCALL, uint32_t, SoundSetIterator_Increment, (uint32_t *it)) {
    uint32_t guard, inner_guard;
    CALL(CritSec_Enter, &guard);
    uint32_t node = *it;
    uint32_t nil = Sound_SetNil;
    uint32_t right = FIELD(uint32_t, node, 8);
    if (right == nil) {
        uint32_t parent = FIELD(uint32_t, node, 4);
        if (*it == FIELD(uint32_t, parent, 8)) {
            do {
                *it = parent;
                parent = FIELD(uint32_t, parent, 4);
            } while (*it == FIELD(uint32_t, parent, 8));
        }
        if (FIELD(uint32_t, *it, 8) != parent) {
            *it = parent;
        }
    } else {
        CALL(CritSec_Enter, &inner_guard);
        uint32_t walk = right;
        uint32_t child = FIELD(uint32_t, walk, 0);
        nil = Sound_SetNil;
        while (child != nil) {
            walk = child;
            child = FIELD(uint32_t, walk, 0);
        }
        CALL_THIS(AT_CritSec_Leave, &inner_guard);
        *it = walk;
    }
    return CALL_THIS(AT_CritSec_Leave, &guard);
}
