#include "../decomp.h"

/* initializes a node's vtable and links it into the doubly linked list owned by param_2 */
GAME_FN(0x4a8240, CDECLCALL, uint32_t, SharedRef_ConstructCopy, (uint32_t *node, uint32_t *owner)) {
    if (node != NULL) {
        node[0] = ADDR(RectRef_Vtable);
        if (owner[2] != 0) {
            node[2] = (uint32_t)owner;
            node[3] = owner[3];
            *(uint32_t *)(owner[3] + 8) = (uint32_t)node;
            owner[3] = (uint32_t)node;
        } else {
            node[2] = 0;
            node[3] = 0;
        }
        node[1] = owner[1];
    }
    return (uint32_t)node;
}
