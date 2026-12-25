#include "../decomp.h"

/* list push_back under critical section: appends a node holding value to a circular list with sentinel at self+4, bumps count */
GAME_FN(0x567300, THISCALL, uint32_t, List_PushBack_567300, (uint32_t self, uint32_t value)) {
    uint32_t cs = self + 0xc;
    CALL(CriticalSection_Enter, cs);
    uint32_t *head = FIELD(uint32_t *, self, 4);
    uint32_t *tail = (uint32_t *)head[1];
    uint32_t *node = (uint32_t *)CALL(new_54a1d0, 0xc);
    uint32_t *a = head;
    if (head == 0) a = node;
    node[0] = (uint32_t)a;
    if (tail == 0) tail = node;
    node[1] = (uint32_t)tail;
    head[1] = (uint32_t)node;
    *(uint32_t *)node[1] = (uint32_t)node;
    if (node + 2 != 0) {
        node[2] = value;
    }
    FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + 1;
    return CALL(CriticalSection_Leave, cs);
}
