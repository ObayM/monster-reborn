#include "../types/std.h"

/* destroys each stored 16-byte object, frees their buffer, clears the container, and releases the shared reference */
GAME_FN(0x484570, THISCALL, void, WarningRef_DestructList, (uint8_t *self)) {
    SharedRef *ring = (SharedRef *)self;
    Vector *items = (Vector *)(self + 0x10);

    uint8_t *end = items->last;
    for (uint8_t *item = items->first; item != end; item += 0x10)
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, item, 0), 0), item, 0);

    CALL(Mem_Free, items->first);
    items->first = NULL;
    items->last = NULL;
    items->end = NULL;

    ring->vtbl = ADDR(PanelRef_Vtable);
    SharedRef *next_ref = (SharedRef *)ring->next;
    if (next_ref) {
        if (next_ref == (SharedRef *)self) {
            uint8_t *owner = (uint8_t *)ring->obj;
            if (owner)
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, owner, 0), 0), owner, 1);
        } else {
            next_ref->prev = ring->prev;
            ring->prev->next = ring->next;
        }
        ring->prev = NULL;
        ring->next = NULL;
    }
    ring->obj = NULL;
    ring->vtbl = ADDR(BaseRef_Vtable);
}
