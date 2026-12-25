#include "../decomp.h"

/* map/tree iterator decrement: moves *it to the in-order predecessor node */
GAME_FN(0x45e0b0, THISCALL, uint32_t, TreeIter_Decrement, (uint32_t **it)) {
    uint32_t lock;
    uint32_t *node;
    uint32_t nil;
    CALL(CritSec_Enter, &lock);
    node = *it;
    if (node[4] == 0 && ((uint32_t *)((uint32_t *)node[1])[1]) == node) {
        *it = (uint32_t *)node[2];
    } else {
        uint32_t *left = (uint32_t *)node[0];
        nil = GAME_VAR(uint32_t, 0x5f3338);
        if ((uint32_t)left != nil) {
            uint32_t *esi = left;
            uint32_t *r;
            CALL(CritSec_Enter, &lock);
            r = (uint32_t *)esi[2];
            if ((uint32_t)r != GAME_VAR(uint32_t, 0x5f3338)) {
                uint32_t n2 = GAME_VAR(uint32_t, 0x5f3338);
                do {
                    esi = r;
                    r = (uint32_t *)esi[2];
                } while ((uint32_t)r != n2);
            }
            CALL_THIS(AT_sub_5c1ec9, &lock);
            *it = esi;
        } else {
            uint32_t *p = (uint32_t *)node[1];
            if (*it == (uint32_t *)p[0]) {
                do {
                    *it = p;
                    p = (uint32_t *)p[1];
                } while (*it == (uint32_t *)p[0]);
            }
            *it = p;
        }
    }
    return CALL_THIS(AT_sub_5c1ec9, &lock);
}
