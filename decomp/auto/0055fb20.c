#include "../decomp.h"

/* std::map/set iterator operator++ (in-order successor), with the iterator's lock objects */
GAME_FN(0x55fb20, THISCALL, uint32_t, SoundSetIterator_Increment, (uint32_t *it)) {
    uint32_t lockA;
    uint32_t lockB;
    uint32_t nil;
    uint32_t node, n, p;

    CALL(CritSec_Enter, &lockA);
    node = *it;
    nil = Sound_SetNil;
    n = FIELD(uint32_t, node, 8);
    if (n == nil) {
        p = FIELD(uint32_t, node, 4);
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
        CALL(CritSec_Enter, &lockB);
        {
            uint32_t l = FIELD(uint32_t, n, 0);
            nil = Sound_SetNil;
            while (l != nil) {
                n = l;
                l = FIELD(uint32_t, n, 0);
            }
        }
        CALL_THIS(AT_CritSec_Leave, &lockB);
        *it = n;
    }
    return CALL_THIS(AT_CritSec_Leave, &lockA);
}
