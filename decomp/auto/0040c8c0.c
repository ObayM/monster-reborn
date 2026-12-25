#include "../decomp.h"

/* links a node into the circular list of another node (or makes it a standalone list head), copying the owner pointer; returns the node */
GAME_FN(0x40c8c0, CDECLCALL, uint32_t, SharedRef_CopyEffect, (uint32_t *node, uint32_t *other)) {
    if (node == NULL) {
        return 0;
    }
    node[0] = ADDR(SharedRef_EffectVtable);
    if (other[2] != 0) {
        node[2] = (uint32_t)other;
        node[3] = other[3];
        ((uint32_t *)other[3])[2] = (uint32_t)node;
        other[3] = (uint32_t)node;
        node[1] = other[1];
        return (uint32_t)node;
    }
    node[2] = 0;
    node[3] = 0;
    node[1] = other[1];
    return (uint32_t)node;
}
