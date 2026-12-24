#include "../decomp.h"

/* one-time cleanup of the global tree object at 0xa53718: erase range, free root, drop lock and refcount */
GAME_FN(0x565290, CDECLCALL, void, sub_565290, (void)) {
    if (GAME_VAR(uint8_t, 0xa53710) & 1) return;
    GAME_VAR(uint8_t, 0xa53710) |= 1;

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *slot = 0xa53718u;

    uint32_t p = GAME_VAR(uint32_t, 0xa5371c);
    uint32_t first = *(uint32_t *)p;

    CALL_THIS(0x565650, 0xa53718u, (uint32_t)slot, first, p);

    uint32_t p2 = GAME_VAR(uint32_t, 0xa5371c);
    CALL_CDECL(0x54a2d0, p2);

    GAME_VAR(uint32_t, 0xa5371c) = 0;
    GAME_VAR(uint32_t, 0xa53724) = 0;

    CALL_THIS(0x5c1e2d, (uint32_t)slot);

    uint32_t rc = GAME_VAR(uint32_t, 0xa53748) - 1;
    GAME_VAR(uint32_t, 0xa53748) = rc;
    if (rc == 0) {
        uint32_t q = GAME_VAR(uint32_t, 0xa53744);
        CALL_CDECL(0x54a2d0, q);
        GAME_VAR(uint32_t, 0xa53744) = 0;
    }

    CALL_THIS(0x5c1ec9, (uint32_t)slot);
}
