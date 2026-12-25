#include "../decomp.h"

/* CRT ftell: returns the current position of a FILE stream, adjusting for buffered data and text-mode newlines */
GAME_FN(0x5c5842, CDECLCALL, int32_t, Crt_FTellLocked, (uint8_t *stream)) {
    int32_t fd = FIELD(int32_t, stream, 0x10);
    int32_t filepos;
    int32_t offset;
    uint32_t flag;
    uint8_t *ptr, *base, *p;

    if (FIELD(int32_t, stream, 4) < 0) {
        FIELD(int32_t, stream, 4) = 0;
    }
    filepos = (int32_t)CALL(Crt_SeekFile, fd, 0, 1);
    if (filepos < 0) {
        return -1;
    }
    flag = FIELD(uint32_t, stream, 0xc);
    if ((flag & 0x108) == 0) {
        return filepos - FIELD(int32_t, stream, 4);
    }
    ptr = FIELD(uint8_t *, stream, 0);
    base = FIELD(uint8_t *, stream, 8);
    offset = (int32_t)(ptr - base);
    if ((flag & 3) != 0) {
        uint8_t *ent = GAME_VAR(uint8_t *, ADDR(Lowio_Blocks) + (fd >> 5) * 4);
        if ((ent[(fd & 0x1f) * 0x24 + 4] & 0x80) != 0) {
            for (p = base; p < ptr; p++) {
                if (*p == '\n') offset++;
            }
        }
    } else {
        if ((flag & 0x80) == 0) {
            *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0x16;
            return -1;
        }
    }
    if (filepos == 0) {
        return offset;
    }
    if ((FIELD(uint8_t, stream, 0xc) & 1) != 0) {
        int32_t cnt = FIELD(int32_t, stream, 4);
        if (cnt == 0) {
            offset = 0;
        } else {
            uint32_t tmp = (uint32_t)((ptr - base) + cnt);
            uint32_t idx = (uint32_t)(fd & 0x1f) * 0x24;
            uint32_t slot = ADDR(Lowio_Blocks) + (uint32_t)(fd >> 5) * 4;
            if ((GAME_VAR(uint8_t *, slot)[idx + 4] & 0x80) != 0) {
                int32_t endpos = (int32_t)CALL(Crt_SeekFile, fd, 0, 2);
                int nz;
                if (endpos == filepos) {
                    uint8_t *q = FIELD(uint8_t *, stream, 8);
                    uint8_t *lim = q + tmp;
                    for (; q < lim; q++) {
                        if (*q == '\n') tmp++;
                    }
                    nz = (FIELD(uint8_t, stream, 0xd) & 0x20) != 0;
                } else {
                    uint32_t v;
                    uint32_t f2;
                    CALL(Crt_SeekFile, fd, filepos, 0);
                    v = 0x200;
                    f2 = FIELD(uint32_t, stream, 0xc);
                    if (tmp > 0x200 || (f2 & 8) == 0 || (f2 & 0x400) != 0) {
                        v = FIELD(uint32_t, stream, 0x18);
                    }
                    tmp = v;
                    nz = (GAME_VAR(uint8_t *, slot)[idx + 4] & 4) != 0;
                }
                if (nz) tmp++;
            }
            filepos -= (int32_t)tmp;
        }
    }
    return offset + filepos;
}
