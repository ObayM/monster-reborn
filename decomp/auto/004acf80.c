#include "../decomp.h"

/* std::map-style iterator decrement: *it is a tree node pointer, moved to the previous node */
GAME_FN(0x4acf80, THISCALL, uint32_t, MapIter_Decrement_4acf80, (uint32_t *self)) {
    uint32_t lock[2];
    uint32_t *node;
    uint32_t cur;
    CALL(CritSec_Enter, &lock[0]);
    node = (uint32_t *)*self;
    if (node[4] == 0 && ((uint32_t *)node[1])[1] == (uint32_t)node) {
        *self = node[2];
    } else {
        uint32_t left = node[0];
        if (left != GAME_VAR(uint32_t, 0x5f6d88)) {
            uint32_t esi = left;
            uint32_t nxt;
            CALL(CritSec_Enter, &lock[0]);
            nxt = FIELD(uint32_t, esi, 8);
            while (nxt != GAME_VAR(uint32_t, 0x5f6d88)) {
                esi = nxt;
                nxt = FIELD(uint32_t, esi, 8);
            }
            CALL_THIS(AT_sub_5c1ec9, &lock[0]);
            *self = esi;
        } else {
            uint32_t *p = (uint32_t *)node[1];
            if (*self == p[0]) {
                do {
                    *self = (uint32_t)p;
                    p = (uint32_t *)p[1];
                } while (*self == p[0]);
            }
            *self = (uint32_t)p;
        }
    }
    (void)cur;
    return CALL_THIS(AT_sub_5c1ec9, &lock[0]);
}
