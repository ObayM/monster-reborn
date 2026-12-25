#include "../decomp.h"

/* CRT _read (read_nolock): reads from a file handle, translating CRLF to LF in text mode */
GAME_FN(0x5cb756, CDECLCALL, int32_t, CRT_Read, (int32_t fh, char *buf, uint32_t count)) {
    uint32_t *pi;
    uint32_t off;
    uint32_t nread;
    uint32_t pre = 0;
    uint8_t flags;
    char ch;
    char *dst = buf;
    char *rd;
    char *p;
    char *end;
    uint32_t err;

    if (count == 0) return 0;
    pi = (uint32_t *)ADDR(Lowio_Blocks) + (fh >> 5);
    off = (uint32_t)(fh & 0x1f) * 0x24;
    flags = FIELD(uint8_t, *pi, off + 4);
    if (flags & 2) return 0;
    rd = buf;
    if ((flags & 0x48) && FIELD(uint8_t, *pi, off + 5) != 10) {
        char c = (char)FIELD(uint8_t, *pi, off + 5);
        count--;
        *buf = c;
        rd = buf + 1;
        pre = 1;
        FIELD(uint8_t, *pi, off + 5) = 10;
    }
    if (WIN32(ReadFile, FIELD(uint32_t, *pi, off), (uint32_t)rd, count, (uint32_t)&nread, 0) == 0) {
        err = WIN32(GetLastError);
        if (err == 5) {
            FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 9;
            FIELD(uint32_t, CALL(Crt_GetDosErrnoPtr), 0) = 5;
        } else {
            if (err == 0x6d) return 0;
            CALL(Errno_MapOsError, err);
        }
        return -1;
    }
    pre += nread;
    flags = FIELD(uint8_t, *pi, off + 4);
    if (!(flags & 0x80)) return (int32_t)pre;
    if (nread != 0 && *buf == '\n') flags |= 4;
    else flags &= 0xfb;
    FIELD(uint8_t, *pi, off + 4) = flags;
    p = buf;
    end = buf + pre;
    if (p < end) {
        do {
            ch = *p;
            if (ch == 0x1a) {
                uint8_t f = FIELD(uint8_t, *pi, off + 4);
                if (!(f & 0x40)) FIELD(uint8_t, *pi, off + 4) = f | 2;
                break;
            }
            if (ch == '\r') {
                if (p < end - 1) {
                    if (p[1] == '\n') {
                        p += 2;
                        *dst++ = '\n';
                    } else {
                        *dst++ = '\r';
                        p++;
                    }
                } else {
                    char c2;
                    p++;
                    if ((WIN32(ReadFile, FIELD(uint32_t, *pi, off), (uint32_t)&c2, 1, (uint32_t)&nread, 0) == 0
                         && WIN32(GetLastError) != 0) || nread == 0) {
                        *dst++ = '\r';
                    } else if ((FIELD(uint8_t, *pi, off + 4) & 0x48) == 0) {
                        if (dst == buf && c2 == '\n') {
                            *dst++ = '\n';
                        } else {
                            CALL(Crt_SeekFileUnlocked, (uint32_t)fh, 0xffffffff, 1);
                            if (c2 != '\n') *dst++ = '\r';
                        }
                    } else {
                        if (c2 == '\n') {
                            *dst++ = '\n';
                        } else {
                            *dst++ = '\r';
                            FIELD(uint8_t, *pi, off + 5) = (uint8_t)c2;
                        }
                    }
                }
            } else {
                *dst++ = ch;
                p++;
            }
        } while (p < end);
    }
    return (int32_t)(dst - buf);
}
