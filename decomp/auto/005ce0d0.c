#include "../decomp.h"

/* CRT _commit: flush the OS file handle behind a file descriptor, updating errno/doserrno on failure */
GAME_FN(0x5ce0d0, CDECLCALL, uint32_t, CRT_Commit_5ce0d0, (uint32_t fd)) {
    uint32_t *chunk;
    uint32_t off;
    uint32_t esi;

    if (fd >= GAME_VAR(uint32_t, 0xa586c0)) goto badfd;

    chunk = (uint32_t *)(0xa585c0 + ((int32_t)fd >> 5) * 4);
    off = (fd & 0x1f) * 0x24;
    if ((*(uint8_t *)(*chunk + off + 4) & 1) == 0) goto badfd;

    CALL_CDECL(0x5ce04f, fd);
    if ((*(uint8_t *)(*chunk + off + 4) & 1) == 0) goto fail_locked;

    {
        uint32_t h = CALL_CDECL(0x5ce00d, fd);
        if (CALL_STD(GAME_VAR(uint32_t, 0x5da0ac), h) == 0)
            esi = CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
        else
            esi = 0;
        if (esi != 0) {
            uint32_t *p = (uint32_t *)CALL_CDECL(0x5c851c);
            *p = esi;
            goto fail_locked;
        }
        CALL_CDECL(0x5ce0ae, fd);
        return esi;
    }

fail_locked:
    {
        uint32_t *p = (uint32_t *)CALL_CDECL(0x5c8513);
        *p = 9;
    }
    esi = 0xffffffff;
    CALL_CDECL(0x5ce0ae, fd);
    return esi;

badfd:
    {
        uint32_t *p = (uint32_t *)CALL_CDECL(0x5c8513);
        *p = 9;
    }
    return 0xffffffff;
}
