#include "../decomp.h"

/* initializes a list node and links it into a circular list if the list is non-empty */
GAME_FN(0x422370, CDECLCALL, void, SharedRef_CopyLanGame, (uint32_t *node, uint32_t *list)) {
    uint32_t next;
    if (node == NULL) {
        return;
    }
    node[0] = ADDR(SharedRef_LanGameVtable);
    next = list[2];
    if (next != NULL) {
        node[2] = (uint32_t)list;
        node[3] = list[3];
        *(uint32_t *)(list[3] + 8) = (uint32_t)node;
        list[3] = (uint32_t)node;
        node[1] = list[1];
        return;
    }
    node[2] = 0;
    node[3] = 0;
    node[1] = list[1];
}
