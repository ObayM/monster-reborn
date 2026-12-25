#include "../types/std.h"

/* copies a shared reference: initializes the node and links it at the tail of the owner ring */
GAME_FN(0x422370, CDECLCALL, void, SharedRef_CopyLanGame, (SharedRef *node, SharedRef *ring)) {
    if (node == NULL) {
        return;
    }
    node->vtbl = ADDR(LanGameRef_Vtable);
    if (ring->next != NULL) {
        node->next = ring;
        node->prev = ring->prev;
        ring->prev->next = node;
        ring->prev = node;
        node->obj = ring->obj;
        return;
    }
    node->next = NULL;
    node->prev = NULL;
    node->obj = ring->obj;
}
