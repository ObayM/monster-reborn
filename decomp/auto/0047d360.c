#include "../decomp.h"

/* builds a "Mege/y/" + "list/" + name string, passes it to the handler at this+0x64, then fills in a time breakdown */
typedef struct {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    char *ptr;          /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t res;       /* 0x0c */
} Str_47d360;
_Static_assert(offsetof(Str_47d360, ptr) == 4 && offsetof(Str_47d360, len) == 8, "Str_47d360");

GAME_FN(0x47d360, THISCALL, void, sub_47d360, (uint8_t *self, const char *name)) {
    Str_47d360 a = {0};
    uint32_t b[4] = {0};
    uint32_t c[4] = {0};
    uint32_t d[4] = {0};
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t n, m, newlen, i;
    const char *p;

    a.alloc = (uint8_t)(uintptr_t)name;
    CALL(RefString_Release, &a, 0);

    n = 0;
    p = (const char *)STR(0x5ec6f8, "list/");
    while (p[n] != 0) n++;
    if ((uint8_t)CALL(StrBuf_Reserve, &a, n, 1)) {
        for (i = 0; i < n; i++) a.ptr[i] = p[i];
        a.len = n;
        a.ptr[n] = 0;
    }

    m = 0;
    while (name[m] != 0) m++;
    if (!(GAME_VAR(uint32_t, String_NoPosition) - a.len > m)) {
        CALL(Xlen_5c1ad6);
    }
    if (m != 0) {
        newlen = a.len + m;
        if ((uint8_t)CALL(StrBuf_Reserve, &a, newlen, 0)) {
            char *dst = a.ptr + a.len;
            for (i = 0; i < m; i++) dst[i] = name[i];
            CALL(sub_402960, &a, newlen);
        }
    }

    {
        const char *s = a.ptr ? a.ptr : (const char *)String_Empty;
        uint32_t rb = CALL(String_Construct, b, s, frame + 0x58);
        uint32_t rc = CALL(String_Construct, c, (const char *)STR(0x5eb5e0, "Mege/y/"), frame + 0x13);
        CALL(StrCopyAppend_40eed0, d, rc, rb);
    }
    {
        uint32_t *vt = *(uint32_t **)(self + 0x64);
        CALL_THIS(vt[0], self + 0x64, d[0], d[1], d[2], d[3]);
    }
    CALL(RefString_Release, c, 1);
    CALL(RefString_Release, b, 1);

    {
        uint8_t *q = FIELD(uint8_t *, self, 0x6c);
        int32_t v = FIELD(int32_t, q, 4);
        FIELD(int32_t, self, 0x60) = 0x13;
        FIELD(int32_t, self, 0x40) = v / 10000000;
        FIELD(uint8_t, self, 0x50) = 0;
        FIELD(int32_t, self, 0x44) = (v / 100000) % 100;
        FIELD(int32_t, self, 0x48) = (v / 1000) % 100;
        FIELD(int32_t, self, 0x4c) = v % 1000;
    }

    if (a.ptr != NULL) {
        char cl = a.ptr[-1];
        if (cl == 0 || cl == (char)0xff) {
            CALL(Mem_Free, a.ptr - 1);
        } else {
            a.ptr[-1] = (char)(cl - 1);
        }
    }
}
