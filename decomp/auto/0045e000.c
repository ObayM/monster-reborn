#include "../decomp.h"

/* std::map/set iterator increment (_Inc): advance *it to the in-order successor, under the container lock */
GAME_FN(0x45e000, THISCALL, uint32_t, MapIter_Inc_45e000, (uint32_t *it)) {
    uint32_t lock1, lock2;
    uint32_t nil;
    CALL(CritSec_Enter, &lock1);
    nil = GAME_VAR(uint32_t, 0x5f3338);
    uint32_t esi = FIELD(uint32_t, *it, 8);
    if (esi == nil) {
        uint32_t p = FIELD(uint32_t, *it, 4);
        if (*it == FIELD(uint32_t, p, 8)) {
            do {
                *it = p;
                p = FIELD(uint32_t, p, 4);
            } while (*it == FIELD(uint32_t, p, 8));
        }
        if (FIELD(uint32_t, *it, 8) != p) {
            *it = p;
        }
    } else {
        CALL(CritSec_Enter, &lock2);
        uint32_t l = FIELD(uint32_t, esi, 0);
        nil = GAME_VAR(uint32_t, 0x5f3338);
        if (l != nil) {
            do {
                esi = l;
                l = FIELD(uint32_t, esi, 0);
            } while (l != nil);
        }
        CALL_THIS(AT_sub_5c1ec9, &lock2);
        *it = esi;
    }
    return CALL_THIS(AT_sub_5c1ec9, &lock1);
}
