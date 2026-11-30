#include "../decomp.h"

/* std::map/set-style erase(first, last): clears the whole tree when the range is begin..end, else erases one node at a time */
GAME_FN(0x4ac4d0, THISCALL, uint32_t *, Tree_EraseRange_4ac4d0, (uint32_t *self, uint32_t *result, uint32_t first, uint32_t last)) {
    uint32_t tmpA, tmpB;
    uint32_t *head = (uint32_t *)self[1];
    if (self[3] != 0 && first == head[0] && last == (uint32_t)head) {
        uint32_t node, next;
        CALL_THIS(0x5c1e2d, &tmpA);
        node = ((uint32_t *)self[1])[1];
        CALL_THIS(0x5c1e2d, &last);
        if (node != GAME_VAR(uint32_t, 0x5f6d88)) {
            do {
                CALL_THIS(0x4acbd0, self, ((uint32_t *)node)[2]);
                next = ((uint32_t *)node)[0];
                CALL_CDECL(0x54a2d0, node);
                node = next;
            } while (next != GAME_VAR(uint32_t, 0x5f6d88));
        }
        CALL_THIS(0x5c1ec9, &last);
        ((uint32_t *)self[1])[1] = GAME_VAR(uint32_t, 0x5f6d88);
        head = (uint32_t *)self[1];
        self[3] = 0;
        head[0] = (uint32_t)head;
        head = (uint32_t *)self[1];
        head[2] = (uint32_t)head;
        head = (uint32_t *)self[1];
        *result = head[0];
        CALL_THIS(0x5c1ec9, &tmpA);
        return result;
    }
    while (first != last) {
        uint32_t old = first;
        CALL_THIS(0x4ac600, &first);
        CALL_THIS(0x4ac6b0, self, &tmpB, old);
    }
    *result = first;
    return result;
}
