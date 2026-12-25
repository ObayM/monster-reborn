#include "../decomp.h"

/* std::map/set iterator increment (_Inc): advance *it to the in-order successor, under the container lock.
 * A tree node keeps left at +0, parent at +4, right at +8; ObjectSet_Nil is the sentinel node. */
GAME_FN(0x45e000, THISCALL, uint32_t, ObjectSet_NextNode, (uint32_t *it)) {
    uint32_t lock1, lock2;
    uint32_t nil;
    CALL(CritSec_Enter, &lock1);
    nil = ObjectSet_Nil;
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
        nil = ObjectSet_Nil;
        if (l != nil) {
            do {
                esi = l;
                l = FIELD(uint32_t, esi, 0);
            } while (l != nil);
        }
        CALL_THIS(AT_CritSec_Leave, &lock2);
        *it = esi;
    }
    return CALL_THIS(AT_CritSec_Leave, &lock1);
}
