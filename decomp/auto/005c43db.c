#include "../decomp.h"

/* sprintf: formats into a stack FILE with no flush, then NUL-terminates */
typedef struct {
    char *ptr;      /* 0x00 */
    int cnt;        /* 0x04 */
    char *base;     /* 0x08 */
    int flag;       /* 0x0c */
    int pad[4];
} FakeFile_5c43db;

GAME_FN(0x5c43db, CDECLCALL, int32_t, sprintf_5c43db, (char *buf, const char *fmt, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)) {
    FakeFile_5c43db f;
    int32_t r;
    f.base = buf;
    f.ptr = buf;
    f.flag = 0x42;
    f.cnt = 0x7fffffff;
    r = (int32_t)CALL_CDECL(0x5c7c96, &f, fmt, (uint32_t)STACK_ARGS(uint32_t, 2));
    f.cnt--;
    if (f.cnt < 0) {
        CALL_CDECL(0x5c7b7e, 0, &f);
    } else {
        *f.ptr = 0;
    }
    return r;
}
