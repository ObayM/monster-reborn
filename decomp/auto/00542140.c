#include "../decomp.h"

/* links a new list node into the global doubly-linked list rooted at 0x5f6dc0 */
GAME_FN(0x542140, CDECLCALL, uint32_t *, List_InsertFront_542140, (uint32_t *node)) {
    uint32_t zero = 0;

    node[0] = 0x5db478;
    if (GAME_VAR(uint32_t, 0x5f6dc8) != zero) {
        node[2] = 0x5f6dc0;
        node[3] = GAME_VAR(uint32_t, 0x5f6dcc);
        *(uint32_t *)(GAME_VAR(uint32_t, 0x5f6dcc) + 8) = (uint32_t)node;
        node[1] = GAME_VAR(uint32_t, 0x5f6dc4);
        GAME_VAR(uint32_t, 0x5f6dcc) = (uint32_t)node;
    } else {
        node[2] = zero;
        node[3] = zero;
        node[1] = GAME_VAR(uint32_t, 0x5f6dc4);
    }
    return node;
}
