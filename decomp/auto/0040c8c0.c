#include "../types/std.h"

/* links a node into the circular list of another node (or makes it a standalone list head), copying the owner pointer; returns the node */
GAME_FN(0x40c8c0, CDECLCALL, uint32_t, SharedRef_CopyEffect, (SharedRef *node, SharedRef *other)) {
    if (node == NULL) {
        return 0;
    }
    node->vtbl = ADDR(EffectRef_Vtable);
    if (other->next != NULL) {
        node->next = other;
        node->prev = other->prev;
        other->prev->next = node;
        other->prev = node;
    } else {
        node->next = NULL;
        node->prev = NULL;
    }
    node->obj = other->obj;
    return (uint32_t)node;
}
