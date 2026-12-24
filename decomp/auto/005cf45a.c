#include "../decomp.h"

/* resizes an open file (fd) to `length` bytes, restoring the file position; returns 0 or -1 */
GAME_FN(0x5cf45a, CDECLCALL, int32_t, File_SetLength_5cf45a, (uint32_t fd, int32_t length)) {
    uint8_t buf[0x1000];
    int32_t saved_pos;
    int32_t remaining;
    int32_t result = 0;
    uint32_t end_pos;
    uint32_t oldmode;

    saved_pos = (int32_t)CALL_CDECL(0x5cb3e6, fd, 0, 1); /* SEEK_CUR */
    if (saved_pos == -1) return -1;

    end_pos = CALL_CDECL(0x5cb3e6, fd, 0, 2); /* SEEK_END */
    if (end_pos == 0xffffffffu) return -1;

    remaining = length - (int32_t)end_pos;

    if (remaining < 0) {
        uint32_t h, ok;
        CALL_CDECL(0x5cb3e6, fd, length, 0); /* SEEK_SET */
        h = CALL_CDECL(0x5ce00d, fd);
        ok = CALL_STD(GAME_VAR(uint32_t, 0x5da0a4), h); /* SetEndOfFile */
        result = (ok != 0) ? 0 : -1;
        if (result == -1) {
            uint32_t *p1 = (uint32_t *)CALL_CDECL(0x5c8513);
            *p1 = 0xd;
            {
                uint32_t last = CALL_STD(GAME_VAR(uint32_t, 0x5da1b0)); /* GetLastError */
                uint32_t *p2 = (uint32_t *)CALL_CDECL(0x5c851c);
                *p2 = last;
            }
        }
    } else if (remaining > 0) {
        CALL_CDECL(0x5c9b50, buf, 0, 0x1000);
        oldmode = CALL_CDECL(0x5cfd09, fd, 0x8000);
        for (;;) {
            uint32_t chunk = (remaining >= 0x1000) ? 0x1000u : (uint32_t)remaining;
            int32_t n = (int32_t)CALL_CDECL(0x5cd55c, fd, buf, chunk);
            if (n == -1) {
                uint32_t *perr = (uint32_t *)CALL_CDECL(0x5c851c);
                if (*perr == 5) {
                    uint32_t *p1 = (uint32_t *)CALL_CDECL(0x5c8513);
                    *p1 = 0xd;
                }
                result = -1;
                break;
            }
            remaining -= n;
            if (remaining <= 0) break;
        }
        CALL_CDECL(0x5cfd09, fd, oldmode);
    }

    CALL_CDECL(0x5cb3e6, fd, saved_pos, 0); /* SEEK_SET */
    return result;
}
