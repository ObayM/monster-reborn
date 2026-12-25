#include "../decomp.h"

/* allocates a 12-byte list node; a NULL link defaults to the node itself, as an empty list's sentinel does */
GAME_FN(0x4a9b90, STDCALL, uint32_t *, List_NewNode, (uint32_t *next, uint32_t prev)) {
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 0xc);
    node[0] = next ? (uint32_t)next : (uint32_t)node;
    node[1] = prev ? prev : (uint32_t)node;
    return node;
}
