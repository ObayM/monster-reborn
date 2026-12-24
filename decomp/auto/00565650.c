#include "../decomp.h"

/* std::map/set-style erase(first, last): clears the whole tree when the range is everything, else erases one element at a time */
GAME_FN(0x565650, THISCALL, uint32_t *, Tree_EraseRange_565650, (uint32_t *self, uint32_t *out, uint32_t first, uint32_t last)) {
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t *lock1 = (uint32_t *)(gf + 0x0c);
    uint32_t *retbuf = (uint32_t *)(gf + 0x10);
    uint32_t *first_slot = (uint32_t *)(gf + 0x28);
    uint32_t *last_slot = (uint32_t *)(gf + 0x2c);

    if (self[3] != 0) {
        uint32_t *head = (uint32_t *)self[1];
        if (first == head[0] && last == (uint32_t)head) {
            uint32_t *node;
            uint32_t *next;

            CALL_THIS(0x5c1e2d, lock1);
            node = (uint32_t *)((uint32_t *)self[1])[1];
            CALL_THIS(0x5c1e2d, last_slot);
            if (node != GAME_VAR(uint32_t *, 0xa53744)) {
                do {
                    CALL_THIS(0x565ca0, self, node[2]);
                    next = (uint32_t *)node[0];
                    CALL_CDECL(0x54a2d0, node);
                    node = next;
                } while (node != GAME_VAR(uint32_t *, 0xa53744));
            }
            CALL_THIS(0x5c1ec9, last_slot);

            ((uint32_t *)self[1])[1] = GAME_VAR(uint32_t, 0xa53744);
            head = (uint32_t *)self[1];
            self[3] = 0;
            head[0] = (uint32_t)head;
            head = (uint32_t *)self[1];
            head[2] = (uint32_t)head;
            *out = *(uint32_t *)self[1];

            CALL_THIS(0x5c1ec9, lock1);
            return out;
        }
    }

    {
        uint32_t cur = first;
        while (cur != last) {
            uint32_t prev = cur;
            CALL_THIS(0x566030, first_slot);
            CALL_THIS(0x565780, self, retbuf, prev);
            cur = *first_slot;
        }
        *out = cur;
        return out;
    }
}
