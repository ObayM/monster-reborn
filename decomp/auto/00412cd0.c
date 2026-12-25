#include "../decomp.h"

/* std::map/set-style erase(first, last): clears the whole tree when the range is everything, else erases one node at a time */
GAME_FN(0x412cd0, THISCALL, uint32_t *, Tree_EraseRange_412cd0, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint32_t tmpA[2];
    uint32_t tmpB[2];
    uint32_t nil;

    if (FIELD(uint32_t, self, 0xc) != 0 &&
        first == FIELD(uint32_t, FIELD(uint32_t, self, 4), 0) &&
        last == FIELD(uint32_t, self, 4)) {
        uint32_t node, cur;
        CALL(CritSec_Enter, &tmpA[0]);
        node = FIELD(uint32_t, FIELD(uint32_t, self, 4), 4);
        CALL(CritSec_Enter, &last);
        nil = GAME_VAR(uint32_t, 0x5f2fc0);
        cur = node;
        if (node != nil) {
            do {
                CALL(Tree_Erase_413660, self, FIELD(uint32_t, cur, 8));
                cur = FIELD(uint32_t, cur, 0);
                CALL(sub_54a2d0, node);
                node = cur;
            } while (cur != GAME_VAR(uint32_t, 0x5f2fc0));
        }
        CALL_THIS(AT_sub_5c1ec9, &last);
        FIELD(uint32_t, FIELD(uint32_t, self, 4), 4) = GAME_VAR(uint32_t, 0x5f2fc0);
        FIELD(uint32_t, self, 0xc) = 0;
        FIELD(uint32_t, FIELD(uint32_t, self, 4), 0) = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, FIELD(uint32_t, self, 4), 8) = FIELD(uint32_t, self, 4);
        *out = FIELD(uint32_t, FIELD(uint32_t, self, 4), 0);
        CALL_THIS(AT_sub_5c1ec9, &tmpA[0]);
        return out;
    }

    while (first != last) {
        uint32_t prev = first;
        CALL(TreeIter_Next_412a60, &first);
        CALL(Tree_Erase_413100, self, &tmpB[0], prev);
    }
    *out = first;
    return out;
}
