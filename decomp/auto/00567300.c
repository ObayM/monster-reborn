#include "../decomp.h"

/* appends a handler object to the circular list of window message handlers */
GAME_FN(0x567300, THISCALL, uint32_t, WindowHandlers_Add, (uint32_t self, uint32_t handler)) {
    uint32_t cs = self + 0xc;
    CALL(Lockable_Enter, cs);
    /* nodes: next, prev, the object that handles messages; head is the list's sentinel */
    uint32_t *head = FIELD(uint32_t *, self, 4);
    uint32_t *tail = (uint32_t *)head[1];
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 0xc);
    uint32_t *next = head;
    if (head == NULL) next = node;
    node[0] = (uint32_t)next;
    if (tail == NULL) tail = node;
    node[1] = (uint32_t)tail;
    head[1] = (uint32_t)node;
    *(uint32_t *)node[1] = (uint32_t)node;
    if (node + 2 != NULL) {
        node[2] = handler;
    }
    FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + 1;
    return CALL(Lockable_Leave, cs);
}
