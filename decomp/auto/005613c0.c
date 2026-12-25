#include "../decomp.h"

/* Rebuilds a string member of the object from [self+0x38] and returns a helper result */
typedef struct StrObj {
    uint8_t alloc;     /* 0x00 */
    char *ptr;         /* 0x04 */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
} StrObj;
_Static_assert(offsetof(StrObj, ptr) == 4 && offsetof(StrObj, len) == 8 && offsetof(StrObj, cap) == 0xc, "StrObj");

static void StrObj_Release_5613c0(char *p) {
    if (p != 0) {
        uint8_t *hdr = (uint8_t *)p - 1;
        uint8_t c = *hdr;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, hdr);
        } else {
            *hdr = (uint8_t)(c - 1);
        }
    }
}

GAME_FN(0x5613c0, THISCALL, uint32_t, TextImage_Draw4x, (uint8_t *self)) {
    char *src;
    StrObj a, b;
    uint32_t len, ok, alen, r, res;
    int skip;

    if (FIELD(uint8_t, self, 0x60) == 0)
        return CALL(TextImage_DrawAcross4x, self);

    src = (char *)FIELD(uint32_t, self, 0x38);
    if (src == 0)
        src = (char *)ADDR(String_Empty);

    a.alloc = ORIG_STACK(uint8_t, 0xb);
    CALL(RefString_Release, &a, 0);

    len = 0;
    while (src[len] != '\0')
        len++;

    ok = CALL(StrBuf_Reserve, &a, len, 1);
    if ((ok & 0xff) != 0) {
        char *dst = a.ptr;
        uint32_t i;
        for (i = 0; i < len; i++)
            dst[i] = src[i];
        a.len = len;
        dst[len] = '\0';
    }

    alen = a.len;
    skip = 0;
    if (alen != 0) {
        uint8_t *p = (uint8_t *)a.ptr;
        if (p == 0)
            p = (uint8_t *)ADDR(String_Empty);
        if (*p == '@')
            skip = 1;
    }

    if (!skip) {
        r = CALL(String_Prepend, &b, 0x40, &a);
        CALL(Str_Assign_544e00, self + 0xc, r);
        StrObj_Release_5613c0(b.ptr);
    }

    res = CALL(TextImage_DrawDown4x, self);
    CALL(Str_Assign_544e00, self + 0xc, &a);
    StrObj_Release_5613c0(a.ptr);
    return res;
}
