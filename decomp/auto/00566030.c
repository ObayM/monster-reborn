#include "../decomp.h"

/* std::map/set iterator operator++ (red-black tree in-order successor), with lock guard objects around the work */
GAME_FN(0x566030, THISCALL, uint32_t, MapIter_Increment_566030, (uint32_t *self)) {
    uint32_t g1, g2;
    uint32_t nil;
    uint32_t node, esi, p;

    CALL(CritSec_Enter, &g1);
    node = *self;
    nil = GAME_VAR(uint32_t, 0xa53744);
    esi = FIELD(uint32_t, node, 8);
    if (esi != nil) {
        CALL(CritSec_Enter, &g2);
        nil = GAME_VAR(uint32_t, 0xa53744);
        while (FIELD(uint32_t, esi, 0) != nil) {
            esi = FIELD(uint32_t, esi, 0);
        }
        CALL_THIS(AT_sub_5c1ec9, &g2);
        *self = esi;
    } else {
        p = FIELD(uint32_t, node, 4);
        while (*self == FIELD(uint32_t, p, 8)) {
            *self = p;
            p = FIELD(uint32_t, p, 4);
        }
        if (FIELD(uint32_t, *self, 8) != p) {
            *self = p;
        }
    }
    return CALL_THIS(AT_sub_5c1ec9, &g1);
}
