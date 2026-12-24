#include "../decomp.h"

/* one-shot cleanup of a global tree and the reference-counted object that owns it */
GAME_FN(0x48e960, THISCALL, void, GlobalTree_Cleanup_48e960, (uint32_t self)) {
    uint8_t flags = GAME_VAR(uint8_t, 0x5f3434);
    if ((flags & 1) != 0) {
        return;
    }
    GAME_VAR(uint8_t, 0x5f3434) = (uint8_t)(flags | 1);

    uint32_t slot = 0x5f3438;
    uint32_t *head = (uint32_t *)GAME_VAR(uint32_t, 0x5f343c);
    uint32_t first = *head;

    CALL_THIS(0x48ef30, (void *)0x5f3438, &slot, (void *)first, head);

    head = (uint32_t *)GAME_VAR(uint32_t, 0x5f343c);
    CALL_CDECL(0x54a2d0, head);

    GAME_VAR(uint32_t, 0x5f343c) = 0;
    GAME_VAR(uint32_t, 0x5f3444) = 0;
    CALL_THIS(0x5c1e2d, &slot);

    uint32_t count = GAME_VAR(uint32_t, 0x5f344c) - 1;
    GAME_VAR(uint32_t, 0x5f344c) = count;
    if (count == 0) {
        uint32_t *ptr = (uint32_t *)GAME_VAR(uint32_t, 0x5f3448);
        CALL_CDECL(0x54a2d0, ptr);
        GAME_VAR(uint32_t, 0x5f3448) = 0;
    }

    CALL_THIS(0x5c1ec9, &slot);
}
