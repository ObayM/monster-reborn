#include "../types/std.h"

/* initializes a node's vtable and links it into the doubly linked list owned by owner */
GAME_FN(0x4a8240, CDECLCALL, uint32_t, SharedRef_ConstructCopy, (SharedRef *node, SharedRef *owner)) {
    if (node != NULL) {
        node->vtbl = ADDR(RectRef_Vtable);
        if (owner->next != NULL) {
            node->next = owner;
            node->prev = owner->prev;
            owner->prev->next = node;
            owner->prev = node;
        } else {
            node->next = NULL;
            node->prev = NULL;
        }
        node->obj = owner->obj;
    }
    return (uint32_t)node;
}
