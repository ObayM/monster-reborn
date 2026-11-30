#include "../decomp.h"

/* remove all nodes from a circular doubly linked list whose value (offset 8) equals the given one */
GAME_FN(0x5493f0, THISCALL, void, List_RemoveAllByValue_5493f0, (uint32_t *self, uint32_t value)) {
    uint32_t *head = (uint32_t *)self[1];
    uint32_t *node = (uint32_t *)head[0];
    if (node != head) {
        do {
            if (node[2] == value) {
                uint32_t *next = (uint32_t *)node[0];
                *(uint32_t *)node[1] = (uint32_t)next;
                *(uint32_t *)(node[0] + 4) = node[1];
                CALL_CDECL(0x54a2d0, node);
                self[2] = self[2] - 1;
                node = next;
            } else {
                node = (uint32_t *)node[0];
            }
        } while (node != (uint32_t *)self[1]);
    }
}
