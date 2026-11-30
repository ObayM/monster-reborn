#include "../decomp.h"

/* checks whether a card in a player's zone slot can be used/activated; shows a message code on failure for the local player */
GAME_FN(0x56b5a0, CDECLCALL, uint32_t, Card_CanUse_56b5a0, (uint32_t player, uint32_t slot)) {
    uint32_t p = player & 1;
    uint32_t off = slot * 0x90 + p * 0xd44;
    uint32_t v;
    uint32_t r;
    int32_t n;

    if ((GAME_VAR(uint32_t, 0xa55d74 + off) & 0xfff) == 0) {
        return 0;
    }
    if (GAME_VAR(uint32_t, 0xa55e00 + off) & 0x20000) {
        if (player != (GAME_VAR(uint32_t, 0xa54e5c) & 1)) {
            return 0;
        }
        CALL_CDECL(0x45e240, 3);
        return 0;
    }
    if (CALL_CDECL(0x5709d0, player, 0x3ca) != 0) goto fail;
    if (CALL_CDECL(0x56d790, player, slot, 0x15c) != 0) goto fail;
    if (CALL_CDECL(0x56d790, player, slot, 0x4dc) != 0) goto fail;

    r = CALL_CDECL(0x4022e0, GAME_VAR(uint32_t, 0xa55d74 + off) & 0xfff);
    n = (int32_t)CALL_CDECL(0x5699c0, 0x536) - (int32_t)((r & 0xffff) == 0x536);
    if (n > 0) goto fail;
    if (CALL_CDECL(0x56db30, player, slot, 0x540) != 0) goto fail;
    if ((int32_t)CALL_CDECL(0x5699c0, 0x148) > 0 &&
        (GAME_VAR(uint8_t, 0xa55d7a + off) & 2) != 0 &&
        (CALL_CDECL(0x56f6d0, player, slot) & 0xffff) == 1) {
        goto fail;
    }

    v = GAME_VAR(uint32_t, 0xa55d74 + off);
    if (CALL_CDECL(0x56b440, v & 0xfff, ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2) == 0) {
        return 1;
    }
    if (player != (GAME_VAR(uint32_t, 0xa54e5c) & 1)) {
        return 0;
    }
    CALL_CDECL(0x45e240, 0x10);
    return 0;

fail:
    if (player == (GAME_VAR(uint32_t, 0xa54e5c) & 1)) {
        CALL_CDECL(0x45e240, 0x12);
    }
    return 0;
}
