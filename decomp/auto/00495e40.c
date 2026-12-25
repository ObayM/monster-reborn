#include "../decomp.h"

/* tree container erase(first, last): clears the whole tree when the range is everything, else erases one by one */
GAME_FN(0x495e40, THISCALL, uint32_t *, ComMap_EraseRange, (uint8_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint8_t lock1[4];
    uint8_t lock2[4];
    uint32_t tmp[2];

    if (FIELD(uint32_t, self, 0xc) != 0 &&
        first == FIELD(uint32_t, FIELD(uint32_t, self, 4), 0) &&
        last == FIELD(uint32_t, self, 4)) {
        uint32_t p, q, nxt;
        CALL(CritSec_Enter, lock1);
        p = FIELD(uint32_t, FIELD(uint32_t, self, 4), 4);
        CALL(CritSec_Enter, lock2);
        q = p;
        if (p != ComMap_Nil) {
            do {
                CALL(ComMap_DestroyNodes, self, FIELD(uint32_t, q, 8));
                nxt = FIELD(uint32_t, q, 0);
                CALL(Mem_Free, p);
                p = nxt;
                q = nxt;
            } while (nxt != ComMap_Nil);
        }
        CALL_THIS(AT_CritSec_Leave, lock2);
        FIELD(uint32_t, FIELD(uint32_t, self, 4), 4) = ComMap_Nil;
        FIELD(uint32_t, self, 0xc) = 0;
        FIELD(uint32_t, FIELD(uint32_t, self, 4), 0) = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, FIELD(uint32_t, self, 4), 8) = FIELD(uint32_t, self, 4);
        *out = FIELD(uint32_t, FIELD(uint32_t, self, 4), 0);
        CALL_THIS(AT_CritSec_Leave, lock1);
        return out;
    }

    while (first != last) {
        uint32_t old = first;
        CALL(ComMap_NextNode, &first);
        CALL(ComMap_Erase, self, tmp, old);
    }
    *out = first;
    return out;
}
