#include "../decomp.h"

/* std::string-style copy constructor (MSVC 6 basic_string): refcounted share when possible, else allocate and copy */
typedef struct StrObj StrObj;
struct StrObj {
    uint8_t alloc;      /* 0x00 */
    uint8_t *ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t res;       /* 0x0c */
};
_Static_assert(offsetof(StrObj, ptr) == 4 && offsetof(StrObj, len) == 8 && offsetof(StrObj, res) == 0xc, "StrObj");

GAME_FN(0x448b00, THISCALL, StrObj *, Str_CopyCtor, (StrObj *self, StrObj *src)) {
    uint32_t n, m, cnt, pos;
    uint8_t *p;

    self->alloc = src->alloc;
    self->ptr = NULL;
    self->len = 0;
    self->res = 0;
    m = GAME_VAR(uint32_t, String_NoPosition);
    cnt = src->len;
    n = cnt;
    if (m < n) n = m;

    if (self == src) {
        if (n != 0) {
            CALL(Xran_5c1d02);
        }
        CALL(Str_Unshare, self);
        pos = self->len - n;
        if (pos < m) m = pos;
        if (m != 0) {
            uint8_t *base = self->ptr + n;
            CALL(memmove_5c38c0, base, base + m, pos - m);
            n = self->len - m;
            if ((uint8_t)CALL(StrBuf_Reserve, self, n, 0) != 0) {
                CALL(sub_402960, self, n);
            }
        }
        CALL(Str_Unshare, self);
        return self;
    }

    if (n != 0 && n == cnt) {
        p = src->ptr;
        if (p == NULL) p = (uint8_t *)String_Empty;
        if (p[-1] < 0xfe) {
            self->ptr = NULL;
            self->len = 0;
            self->res = 0;
            p = src->ptr;
            if (p == NULL) p = (uint8_t *)String_Empty;
            self->ptr = p;
            self->len = src->len;
            self->res = src->res;
            p[-1] = (uint8_t)(p[-1] + 1);
            return self;
        }
    }

    if ((uint8_t)CALL(StrBuf_Reserve, self, n, 1) != 0) {
        uint8_t *s = src->ptr;
        uint8_t *d;
        uint32_t i;
        if (s == NULL) s = (uint8_t *)String_Empty;
        d = self->ptr;
        for (i = 0; i < n; i++) d[i] = s[i];
        CALL(sub_402960, self, n);
    }
    return self;
}
