#include "../decomp.h"

/* CRT _flush-style helper: writes buffered data of a FILE and resets the buffer */
typedef struct CrtFile {
    char *ptr;      /* 0x00 */
    int cnt;        /* 0x04 */
    char *base;     /* 0x08 */
    uint32_t flag;  /* 0x0c */
    int file;       /* 0x10 */
} CrtFile;
_Static_assert(offsetof(CrtFile, ptr) == 0 && offsetof(CrtFile, cnt) == 4 && offsetof(CrtFile, base) == 8 && offsetof(CrtFile, flag) == 0xc && offsetof(CrtFile, file) == 0x10, "CrtFile");

GAME_FN(0x5cb078, CDECLCALL, int32_t, Crt_Flush, (CrtFile *f)) {
    int32_t ret = 0;
    if ((f->flag & 3) == 2 && (f->flag & 0x108) != 0) {
        int32_t n = (int32_t)(f->ptr - f->base);
        if (n > 0) {
            int32_t w = (int32_t)CALL(IndexedTable_CallLocked, f->file, f->base, n);
            if (w == n) {
                if (f->flag & 0x80) {
                    f->flag &= 0xfffffffd;
                }
            } else {
                f->flag |= 0x20;
                ret = -1;
            }
        }
    }
    f->cnt = 0;
    f->ptr = f->base;
    return ret;
}
