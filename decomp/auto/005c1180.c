#include "../decomp.h"

/* Initialises the sound-file table: builds full paths from a base dir and the name list at 0x5f0a30 */
GAME_FN(0x5c1180, CDECLCALL, uint32_t, Sound_InitPaths_5c1180, (uint32_t baseDir)) {
    if (GAME_VAR(uint8_t, 0xa538c4) != 0) {
        return 0;
    }
    CALL_CDECL(0x5c0540, 0xa538a0, 0, 9);
    GAME_VAR(uint32_t, 0xa538a4) = 0x57331002;
    CALL_CDECL(0x5c1a00);
    if (baseDir == 0) {
        CALL_CDECL(0x5c1280);
        return 0;
    }
    GAME_VAR(uint32_t, 0xa538c8) = baseDir;
    GAME_VAR(int32_t, 0xa538a0) = 0;
    if (GAME_VAR(uint32_t, 0x5f0a30) == 0) {
        CALL_CDECL(0x5c1280);
        return 0;
    }
    {
        int32_t n = 0;
        uint32_t p = 0x5f0a30;
        uint32_t next;
        do {
            next = *(uint32_t *)(p + 0x10);
            p += 0x10;
            n++;
        } while (next != 0);
        GAME_VAR(int32_t, 0xa538a0) = n;
        if (n == 0) {
            CALL_CDECL(0x5c1280);
            return 0;
        }
        GAME_VAR(uint32_t, 0xa538c0) = CALL_CDECL(0x54a1d0, (uint32_t)n << 8);
        if (GAME_VAR(uint32_t, 0xa538c0) == 0) {
            CALL_CDECL(0x5c1280);
            return 0;
        }
    }
    {
        int32_t i = 0;
        uint32_t off = 0;
        uint32_t src = 0x5f0a30;
        while (i < GAME_VAR(int32_t, 0xa538a0)) {
            CALL_CDECL(GAME_VAR(uint32_t, 0x5da2b4), GAME_VAR(uint32_t, 0xa538c0) + off,
                       0x5f0a0c, GAME_VAR(uint32_t, 0xa538c8), *(uint32_t *)src);
            i++;
            src += 0x10;
            off += 0x100;
        }
    }
    GAME_VAR(uint32_t, 0x5f0a24) = 0x7f;
    GAME_VAR(uint32_t, 0x5f0a28) = 0x7f;
    GAME_VAR(uint8_t, 0xa538c4) = 1;
    return 1;
}
