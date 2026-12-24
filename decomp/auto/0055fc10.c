#include "../decomp.h"

/* std::map-style red-black tree iterator: advance to the next node (operator++ on iterator at *self) */
GAME_FN(0x55fc10, THISCALL, uint32_t, MapIter_Next_55fc10, (uint32_t *self)) {
    uint32_t guard[2];
    uint32_t *node;
    CALL_THIS(0x5c1e2d, &guard[0]);
    node = (uint32_t *)*self;
    if (node[4] == 0 && ((uint32_t *)((uint32_t *)node[1])[1]) == node) {
        *self = node[2];
    } else {
        uint32_t c = node[0];
        if (c == GAME_VAR(uint32_t, 0xa53708)) {
            uint32_t *p = (uint32_t *)node[1];
            if (*self == p[0]) {
                do {
                    *self = (uint32_t)p;
                    p = (uint32_t *)p[1];
                } while (*self == p[0]);
            }
            *self = (uint32_t)p;
        } else {
            uint32_t n;
            CALL_THIS(0x5c1e2d, &guard[0]);
            n = ((uint32_t *)c)[2];
            while (n != GAME_VAR(uint32_t, 0xa53708)) {
                c = n;
                n = ((uint32_t *)c)[2];
            }
            CALL_THIS(0x5c1ec9, &guard[0]);
            *self = c;
        }
    }
    return CALL_THIS(0x5c1ec9, &guard[0]);
}
