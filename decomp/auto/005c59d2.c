#include "../decomp.h"

/* fread: read count*size bytes from a FILE stream into a buffer (MSVC CRT _fread_lk) */
GAME_FN(0x5c59d2, CDECLCALL, uint32_t, Crt_FReadLocked, (uint8_t *buf, uint32_t size, uint32_t count, uint32_t *stream)) {
    uint32_t total = size * count;
    uint32_t remaining;
    uint32_t bufsize;
    uint8_t *dst = buf;
    uint32_t *s = stream;

    if (total == 0) {
        return 0;
    }
    remaining = total;
    if (*(uint16_t *)&s[3] & 0x10c) {
        bufsize = s[6];
    } else {
        bufsize = 0x1000;
    }
    do {
        uint32_t cnt;
        if ((*(uint16_t *)&s[3] & 0x10c) && (cnt = s[1]) != 0) {
            uint32_t n = remaining;
            if (!(remaining < cnt)) {
                n = cnt;
            }
            CALL(Memory_MoveBlock, dst, s[0], n);
            remaining -= n;
            s[1] -= n;
            s[0] += n;
            dst += n;
        } else if (remaining < bufsize) {
            int32_t c = (int32_t)CALL(Crt_Filbuf, s);
            if (c == -1) {
                return (total - remaining) / size;
            }
            *dst = (uint8_t)c;
            bufsize = s[6];
            dst++;
            remaining--;
        } else {
            uint32_t n = remaining;
            int32_t r;
            if (bufsize != 0) {
                n = remaining - (remaining % bufsize);
            }
            r = (int32_t)CALL(Crt_ReadLocked, s[4], dst, n);
            if (r == 0) {
                s[3] |= 0x10;
                return (total - remaining) / size;
            }
            if (r == -1) {
                s[3] |= 0x20;
                return (total - remaining) / size;
            }
            remaining -= (uint32_t)r;
            dst += r;
        }
    } while (remaining != 0);
    return count;
}
