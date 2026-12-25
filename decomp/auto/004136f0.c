#include "../decomp.h"

/* std::map-style iterator decrement (--it) on a node pointer stored at *self */
GAME_FN(0x4136f0, THISCALL, uint32_t, MapIter_Decrement_4136f0, (uint32_t *self)) {
    uint32_t lockA[2];
    uint32_t lockB[2];
    uint32_t *node;

    CALL(CritSec_Enter, &lockA[0]);
    node = (uint32_t *)*self;
    if (node[4] == 0 && ((uint32_t *)node[1])[1] == (uint32_t)node) {
        *self = node[2];
    } else {
        uint32_t n = node[0];
        if (n == GAME_VAR(uint32_t, 0x5f2fc0)) {
            uint32_t *p = (uint32_t *)node[1];
            if (*self == p[0]) {
                do {
                    *self = (uint32_t)p;
                    p = (uint32_t *)p[1];
                } while (*self == p[0]);
            }
            *self = (uint32_t)p;
        } else {
            uint32_t esi = n;
            uint32_t eax;
            CALL(CritSec_Enter, &lockB[0]);
            eax = ((uint32_t *)esi)[2];
            if (eax != GAME_VAR(uint32_t, 0x5f2fc0)) {
                do {
                    esi = eax;
                    eax = ((uint32_t *)esi)[2];
                } while (eax != GAME_VAR(uint32_t, 0x5f2fc0));
            }
            CALL_THIS(AT_sub_5c1ec9, &lockB[0]);
            *self = esi;
        }
    }
    return CALL_THIS(AT_sub_5c1ec9, &lockA[0]);
}
