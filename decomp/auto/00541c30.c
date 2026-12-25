#include "../decomp.h"

typedef struct Str_541c30 {
    uint8_t alloc;      /* 0x00 */
    uint8_t *ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} Str_541c30;
_Static_assert(offsetof(Str_541c30, ptr) == 4 && offsetof(Str_541c30, len) == 8 && offsetof(Str_541c30, cap) == 0xc, "Str_541c30");

static uint8_t *Unshare_541c30(Str_541c30 *t, uint8_t *p) {
    if (p) {
        uint8_t b = p[-1];
        if (b != 0 && b != 0xff) {
            CALL(StrBuf_Reserve, t, t->len, 0);
            p = t->ptr;
        }
        if (p) {
            p[-1] = 0xff;
            p = t->ptr;
        }
    }
    return p;
}

/* copies a path string, stripping everything up to and including the last '\\' or '/'; empty source yields a default constant string */
GAME_FN(0x541c30, CDECLCALL, Str_541c30 *, Path_StripDir, (Str_541c30 *ret, Str_541c30 *src)) {
    if (src->len == 0) {
        const char *k = (const char *)0x5f23d4;
        uint32_t n = 0;
        ret->alloc = (uint8_t)(uint32_t)ret;
        CALL(RefString_Release, ret, 0);
        while (k[n]) n++;
        if ((uint8_t)CALL(StrBuf_Reserve, ret, n, 1)) {
            uint8_t *d = ret->ptr;
            uint32_t i;
            for (i = 0; i < n; i++) d[i] = (uint8_t)k[i];
            ret->len = n;
            ret->ptr[n] = 0;
        }
        return ret;
    } else {
        Str_541c30 tmp;
        uint8_t *edi, *p, *last;
        uint32_t cl;
        tmp.alloc = (uint8_t)(uint32_t)ret;
        CALL(RefString_Release, &tmp, 0);
        CALL(String_AssignSub, &tmp, src, 0, GAME_VAR(uint32_t, String_NoPosition));
        edi = Unshare_541c30(&tmp, tmp.ptr);

        last = 0;
        p = edi;
        cl = 0;
        while (*p != 0) {
            uint8_t al = *p;
            if (cl) {
                cl = 0;
                p++;
            } else if (GAME_VAR(uint8_t, 0xa59841 + al) & 4) {
                cl = 1;
                p++;
            } else {
                cl = 0;
                if (al == 0x5c || al == 0x2f) last = p;
                p++;
            }
        }

        if (last != 0) {
            uint32_t pos, n;
            edi = Unshare_541c30(&tmp, edi);
            last++;
            CALL(sub_44ee30, &tmp);
            if (edi == 0) pos = 0;
            else pos = (uint32_t)(edi - tmp.ptr);
            if (last == 0) n = 0;
            else n = (uint32_t)(last - edi);
            CALL(String_Erase, &tmp, pos, n);
        }

        ret->alloc = tmp.alloc;
        ret->ptr = 0;
        ret->len = 0;
        ret->cap = 0;
        CALL(String_AssignSub, ret, &tmp, 0, GAME_VAR(uint32_t, String_NoPosition));
        {
            uint8_t *q = tmp.ptr;
            if (q != 0) {
                uint8_t b = q[-1];
                if (b != 0 && b != 0xff) {
                    q[-1] = b - 1;
                    return ret;
                }
                CALL(Mem_Free, q - 1);
            }
        }
        return ret;
    }
}
