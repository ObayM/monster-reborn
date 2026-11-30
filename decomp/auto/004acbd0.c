#include "../decomp.h"

/* recursively frees a tree's nodes (std::map-style _Erase); right child at +0, left subtree at +8 */
GAME_FN(0x4acbd0, THISCALL, void, Tree_Erase_4acbd0, (uint32_t this_, uint32_t *node)) {
    uint32_t local = 0;
    uint32_t *next;
    CALL_THIS(0x5c1e2d, &local);
    if (node != GAME_VAR(uint32_t *, 0x5f6d88)) {
        do {
            CALL_THIS(0x4acbd0, this_, node[2]);
            next = (uint32_t *)node[0];
            CALL_CDECL(0x54a2d0, node);
            node = next;
        } while (next != GAME_VAR(uint32_t *, 0x5f6d88));
    }
    CALL_THIS(0x5c1ec9, &local);
}
