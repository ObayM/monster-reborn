#include "../decomp.h"

/* one-shot teardown of the global tree and its associated resources */
GAME_FN(0x54a410, CDECLCALL, void, GlobalCleanup_54a410, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa52e68);
    if ((flags & 1) != 0) {
        return;
    }
    GAME_VAR(uint8_t, 0xa52e68) = (uint8_t)(flags | 1);

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *slot = 0xa52e70u;

    uint32_t *range_ptr = (uint32_t *)GAME_VAR(uint32_t, 0xa52e74);
    uint32_t first = *range_ptr;
    CALL_THIS(0x54a570, 0xa52e70u, slot, first, (uint32_t)range_ptr);

    CALL_CDECL(0x54a2d0, GAME_VAR(uint32_t, 0xa52e74));

    GAME_VAR(uint32_t, 0xa52e74) = 0;
    GAME_VAR(uint32_t, 0xa52e7c) = 0;
    CALL_THIS(0x5c1e2d, (uint32_t)slot);

    uint32_t count = GAME_VAR(uint32_t, 0xa52e8c) - 1;
    GAME_VAR(uint32_t, 0xa52e8c) = count;
    if (count == 0) {
        CALL_CDECL(0x54a2d0, GAME_VAR(uint32_t, 0xa52e88));
        GAME_VAR(uint32_t, 0xa52e88) = 0;
    }

    CALL_CDECL(0x5c1ec9);
}
