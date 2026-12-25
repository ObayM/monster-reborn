#include "../decomp.h"

typedef struct GameFile {
    uint32_t ptr;       /* 0x00 */
    uint32_t cnt;       /* 0x04 */
    uint32_t base;      /* 0x08 */
    uint32_t flag;      /* 0x0c */
    uint32_t fd;        /* 0x10 */
    uint32_t charbuf;   /* 0x14 */
    uint32_t bufsiz;    /* 0x18 */
    uint32_t tmpfname;  /* 0x1c */
} GameFile;

_Static_assert(offsetof(GameFile, ptr) == 0x00 &&
               offsetof(GameFile, cnt) == 0x04 &&
               offsetof(GameFile, base) == 0x08 &&
               offsetof(GameFile, flag) == 0x0c &&
               offsetof(GameFile, fd) == 0x10 &&
               offsetof(GameFile, charbuf) == 0x14 &&
               offsetof(GameFile, bufsiz) == 0x18 &&
               offsetof(GameFile, tmpfname) == 0x1c, "GameFile");

static int32_t Sar32(int32_t v, unsigned n) {
    n &= 31u;
    if (v < 0) {
        return (int32_t)~((~(uint32_t)v) >> n);
    }
    return (int32_t)((uint32_t)v >> n);
}

/* Writes one character to a CRT FILE stream, handling buffering and flushing. */
GAME_FN(0x5c7b7e, CDECLCALL, uint32_t, CRT_Fputc, (uint32_t c, GameFile *file)) {
    uint32_t flag0 = file->flag;
    uint32_t fd = file->fd;
    uint32_t cslot = c;
    uint32_t written = 0;
    int32_t edi;

    if ((flag0 & 0x82) == 0 || (flag0 & 0x40) != 0) {
        file->flag = flag0 | 0x20;
        return 0xffffffff;
    }

    if (flag0 & 1) {
        file->cnt = 0;
        if ((flag0 & 0x10) == 0) {
            file->flag = flag0 | 0x20;
            return 0xffffffff;
        }
        uint32_t base_tmp = file->base;
        file->ptr = base_tmp;
        file->flag = flag0 & ~1u;
    }

    {
        uint32_t f = file->flag;
        file->cnt = 0;
        uint32_t f2 = (f & ~0x10u) | 0x2u;
        file->flag = f2;

        if ((f2 & 0x10c) == 0) {
            int skip = 0;
            if (file == (GameFile *)0x5f1c38 || file == (GameFile *)0x5f1c58) {
                if (CALL(CRT_FdIsDevice, fd) != 0)
                    skip = 1;
            }
            if (!skip) {
                CALL(CRT_GetBuf, file);
            }
        }
    }

    if ((file->flag & 0x108) == 0) {
        edi = 1;
        written = CALL(Crt_WriteFile, fd, (uint32_t)&cslot, 1);
    } else {
        uint32_t base = file->base;
        uint32_t ptr = file->ptr;

        edi = (int32_t)(ptr - base);
        file->ptr = base + 1u;
        file->cnt = file->bufsiz - 1u;

        if (edi > 0) {
            written = CALL(Crt_WriteFile, fd, base, (uint32_t)edi);
        } else {
            uint32_t eax;
            if (fd == 0xffffffff) {
                eax = ADDR(Stdio_ConsoleFile);
            } else {
                int32_t idx = Sar32((int32_t)fd, 5);
                uint32_t entry = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + (uint32_t)idx * 4u);
                uint32_t off = fd & 0x1f;
                eax = entry + off * 0x24u;
            }
            if ((*(uint8_t *)(uintptr_t)(eax + 4u) & 0x20) != 0) {
                CALL(Crt_SeekFile, fd, 0, 2);
            }
        }

        *(uint8_t *)(uintptr_t)file->base = (uint8_t)cslot;
    }

    if (written == (uint32_t)edi) {
        return cslot & 0xff;
    }

    file->flag |= 0x20;
    return 0xffffffff;
}
