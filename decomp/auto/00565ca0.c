#include "../decomp.h"

/* recursively frees a red-black tree node chain (std::map-style _Erase), walking right links in a loop */
GAME_FN(0x565ca0, THISCALL, uint32_t, Tree_Erase_565ca0, (void *self, uint32_t *node)) {
    uint32_t lockit;
    CALL_THIS(0x5c1e2d, &lockit);
    if (node != GAME_VAR(uint32_t *, 0xa53744)) {
        uint32_t *cur = node;
        uint32_t *next;
        do {
            CALL_THIS(0x565ca0, self, cur[2]);
            next = (uint32_t *)cur[0];
            CALL_CDECL(0x54a2d0, cur);
            cur = next;
        } while (cur != GAME_VAR(uint32_t *, 0xa53744));
    }
    return CALL_THIS(0x5c1ec9, &lockit);
}
