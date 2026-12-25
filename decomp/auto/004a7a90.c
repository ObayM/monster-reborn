#include "../types/std.h"

/* constructs a temporary in its own argument slots, then either destroys it or links it into a doubly-linked list */
GAME_FN(0x4a7a90, THISCALL, void, Vector_PushRectRef,
    (Vector *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    SharedRef *node = STACK_ARGS(SharedRef, 0);

    CALL(Vector_InsertSharedRefs, self, (SharedRef *)self->last, 1, node);

    /* what the list left in the node's ring slot: NULL means it never took the value, itself means it copied it */
    SharedRef *next = node->next;
    node->vtbl = ADDR(RectRef_Vtable);
    if (next == 0)
        return;
    if (next == node) {
        CALL(Mem_Free, node->obj);
        return;
    }
    next->prev = node->prev;
    node->prev->next = node->next;
}
