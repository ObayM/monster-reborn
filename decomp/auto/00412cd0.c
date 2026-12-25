#include "../pixels.h"

/* std::map/set-style erase(first, last): clears the whole tree when the range is everything, else erases one node at a time */
GAME_FN(0x412cd0, THISCALL, uint32_t *, DwordMap_EraseRange, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint32_t lock[2];
    uint32_t erased[2];

    if (FIELD(uint32_t, self, 0xc) != 0 &&
        first == FIELD(uint32_t, FIELD(uint32_t, self, 4), 0) &&
        last == FIELD(uint32_t, self, 4)) {
        CALL(CritSec_Enter, &lock[0]);
        uint32_t node = FIELD(uint32_t, FIELD(uint32_t, self, 4), 4);
        CALL(CritSec_Enter, &last);
        uint32_t cur = node;
        while (node != DwordMap_Nil) {
            CALL(DwordMap_DeleteSubtree, self, FIELD(uint32_t, cur, 8));
            cur = FIELD(uint32_t, cur, 0);
            CALL(Mem_Free, node);
            node = cur;
        }
        CALL_THIS(AT_CritSec_Leave, &last);
        FIELD(uint32_t, FIELD(uint32_t, self, 4), 4) = DwordMap_Nil;
        FIELD(uint32_t, self, 0xc) = 0;
        FIELD(uint32_t, FIELD(uint32_t, self, 4), 0) = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, FIELD(uint32_t, self, 4), 8) = FIELD(uint32_t, self, 4);
        *out = FIELD(uint32_t, FIELD(uint32_t, self, 4), 0);
        CALL_THIS(AT_CritSec_Leave, &lock[0]);
        return out;
    }

    while (first != last) {
        uint32_t node = first;
        CALL(DwordMap_Next, &first);
        CALL(DwordMap_EraseNode, self, &erased[0], node);
    }
    *out = first;
    return out;
}
