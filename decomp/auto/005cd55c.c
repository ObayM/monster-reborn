#include "../decomp.h"

/* CRT _write: writes to an fd table entry, with text-mode LF->CRLF translation, append seek and Ctrl-Z EOF handling */
GAME_FN(0x5cd55c, CDECLCALL, int32_t, CRT_write_5cd55c, (uint32_t fd, char *buf, uint32_t count))
{
    uint32_t writtenTotal = 0;  /* [ebp-0x8] */
    uint32_t newlineCount = 0;  /* [ebp-0x10] */
    uint32_t written;           /* [ebp-0xc] */
    uint32_t err;
    char outbuf[0x401];
    uint32_t tblSlot;
    uint32_t off;

    if (count == 0)
        return 0;

    tblSlot = 0xa585c0u + (uint32_t)((int32_t)fd >> 5) * 4u;
    off = (fd & 0x1fu) * 0x24u;

    if (*(uint8_t *)(*(uint32_t *)tblSlot + off + 4) & 0x20)
        CALL_CDECL(0x5cb3e6, fd, 0, 2);

    {
        uint32_t entry = *(uint32_t *)tblSlot + off;
        if (!(*(uint8_t *)(entry + 4) & 0x80)) {
            if (!CALL_STD(GAME_VAR(uint32_t, 0x5da06c), *(uint32_t *)entry, buf, count, &written, 0)) {
                err = CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
            } else {
                err = 0;
                writtenTotal = written;
            }
        } else {
            char *cursor = buf;
            err = 0;
            for (;;) {
                char *p = outbuf;
                uint32_t len;
                uint32_t handle;
                while (count > (uint32_t)(cursor - buf)) {
                    char c = *cursor++;
                    if (c == '\n') {
                        newlineCount++;
                        *p++ = '\r';
                    }
                    *p++ = c;
                    if ((int32_t)(p - outbuf) >= 0x400)
                        break;
                }
                len = (uint32_t)(p - outbuf);
                handle = *(uint32_t *)(*(uint32_t *)tblSlot + off);
                if (!CALL_STD(GAME_VAR(uint32_t, 0x5da06c), handle, outbuf, len, &written, 0)) {
                    err = CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
                    break;
                }
                writtenTotal += written;
                if ((int32_t)written < (int32_t)len)
                    break;
                if (count <= (uint32_t)(cursor - buf))
                    break;
            }
        }
    }

    if (writtenTotal != 0)
        return (int32_t)(writtenTotal - newlineCount);
    if (err != 0) {
        if (err == 5) {
            *(uint32_t *)CALL_CDECL(0x5c8513) = 9;
            *(uint32_t *)CALL_CDECL(0x5c851c) = 5;
        } else {
            CALL_CDECL(0x5c84a0, err);
        }
        return -1;
    }
    if ((*(uint8_t *)(*(uint32_t *)tblSlot + off + 4) & 0x40) && (*(uint8_t *)buf == 0x1a))
        return 0;
    *(uint32_t *)CALL_CDECL(0x5c8513) = 0x1c;
    *(uint32_t *)CALL_CDECL(0x5c851c) = 0;
    return -1;
}
