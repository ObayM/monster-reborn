#include "../decomp.h"

/* tree container erase(first, last): clears the whole tree when the range is everything, else erases one by one */
GAME_FN(0x495e40, THISCALL, uint32_t *, Tree_EraseRange_495e40, (uint8_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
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
        if (p != GAME_VAR(uint32_t, 0x5f3514)) {
            do {
                CALL(TreeNode_DestroyRecursive, self, FIELD(uint32_t, q, 8));
                nxt = FIELD(uint32_t, q, 0);
                CALL(sub_54a2d0, p);
                p = nxt;
                q = nxt;
            } while (nxt != GAME_VAR(uint32_t, 0x5f3514));
        }
        CALL_THIS(AT_sub_5c1ec9, lock2);
        FIELD(uint32_t, FIELD(uint32_t, self, 4), 4) = GAME_VAR(uint32_t, 0x5f3514);
        FIELD(uint32_t, self, 0xc) = 0;
        FIELD(uint32_t, FIELD(uint32_t, self, 4), 0) = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, FIELD(uint32_t, self, 4), 8) = FIELD(uint32_t, self, 4);
        *out = FIELD(uint32_t, FIELD(uint32_t, self, 4), 0);
        CALL_THIS(AT_sub_5c1ec9, lock1);
        return out;
    }

    while (first != last) {
        uint32_t old = first;
        CALL(MapIter_Inc_496460, &first);
        CALL(Map_Erase_495920, self, tmp, old);
    }
    *out = first;
    return out;
}
