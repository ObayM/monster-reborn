#include "../decomp.h"

/* std::map-style red-black tree iterator: advance to the next node (operator++ on iterator at *self) */
GAME_FN(0x55fc10, THISCALL, uint32_t, SoundSetIterator_Next, (uint32_t *self)) {
    uint32_t guard[2];
    uint32_t *node;
    CALL(CritSec_Enter, &guard[0]);
    node = (uint32_t *)*self;
    if (node[4] == 0 && ((uint32_t *)((uint32_t *)node[1])[1]) == node) {
        *self = node[2];
    } else {
        uint32_t left = node[0];
        if (left == Sound_SetNil) {
            uint32_t *parent = (uint32_t *)node[1];
            if (*self == parent[0]) {
                do {
                    *self = (uint32_t)parent;
                    parent = (uint32_t *)parent[1];
                } while (*self == parent[0]);
            }
            *self = (uint32_t)parent;
        } else {
            uint32_t right;
            CALL(CritSec_Enter, &guard[0]);
            right = ((uint32_t *)left)[2];
            while (right != Sound_SetNil) {
                left = right;
                right = ((uint32_t *)left)[2];
            }
            CALL_THIS(AT_CritSec_Leave, &guard[0]);
            *self = left;
        }
    }
    return CALL_THIS(AT_CritSec_Leave, &guard[0]);
}
