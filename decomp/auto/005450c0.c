#include "../decomp.h"

/* temporary string object as laid out on the stack: allocator byte, then ptr/len/cap */
typedef struct TmpStr {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];
    uint8_t *ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} TmpStr;
_Static_assert(offsetof(TmpStr, ptr) == 4 && offsetof(TmpStr, len) == 8 && offsetof(TmpStr, cap) == 0xc, "TmpStr");

/* formats a printf-style message into a temporary string and assigns it to the string object p1 */
GAME_FN(0x5450c0, CDECLCALL, void, Str_Format_5450c0, (uint32_t p1, const char *fmt)) {
    char buf[512];
    TmpStr s;
    uint32_t n, i;

    CALL_STD(GAME_VAR(uint32_t, 0x5da26c), buf, fmt, (uint32_t)((uint32_t *)&fmt + 1));
    s.alloc = 0;
    n = 0;
    while (buf[n] != '\0') n++;
    s.ptr = 0;
    s.len = 0;
    s.cap = 0;
    if ((uint8_t)CALL_THIS(0x402980, &s, n, 1) != 0) {
        for (i = 0; i < n; i++) s.ptr[i] = (uint8_t)buf[i];
        s.len = n;
        s.ptr[n] = 0;
    }
    CALL_THIS(0x544f80, p1, &s);
    if (s.ptr != 0) {
        uint8_t c = s.ptr[-1];
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, s.ptr - 1);
        } else {
            s.ptr[-1] = (uint8_t)(c - 1);
        }
    }
}
