#include "../decomp.h"

typedef struct {
    char *ptr;      /* 0x00 */
    int32_t cnt;    /* 0x04 */
    char *base;     /* 0x08 */
    int32_t flag;   /* 0x0c */
    int32_t pad[4];
} FakeFile_5c43db;

/* sprintf: format into a stack FILE, then terminate the buffer */
GAME_FN(0x5c43db, CDECLCALL, int32_t, Sprintf_Format, (char *buf, const char *fmt, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)) {
    FakeFile_5c43db f;
    f.base = buf;
    f.ptr = buf;
    f.flag = 0x42;
    f.cnt = 0x7fffffff;
    int32_t written = (int32_t)CALL(Output_PrintfCore, &f, fmt, (uint32_t *)STACK_ARGS(uint32_t, 2));
    f.cnt--;
    if (f.cnt < 0) {
        CALL(CRT_Fputc, 0, &f);
    } else {
        *f.ptr = 0;
    }
    return written;
}
