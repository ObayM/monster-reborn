#include "../decomp.h"

typedef struct LocalStr {
    uint8_t flag;       /* 0x00 */
    uint8_t pad[3];     /* 0x01 */
    char *data;         /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} LocalStr;
_Static_assert(offsetof(LocalStr, flag) == 0 && offsetof(LocalStr, data) == 4 &&
               offsetof(LocalStr, len) == 8 && offsetof(LocalStr, cap) == 0xc &&
               sizeof(LocalStr) == 0x10, "LocalStr");

static uint32_t cstr_len(const char *s) {
    const volatile uint8_t *p = (const volatile uint8_t *)s;
    uint32_t n = 0;
    while (p[n] != 0) {
        n++;
    }
    return n;
}

static void copy_bytes(void *dst, const void *src, uint32_t n) {
    volatile uint8_t *d = (volatile uint8_t *)dst;
    const volatile uint8_t *s = (const volatile uint8_t *)src;
    uint32_t i;
    for (i = 0; i < n; i++) {
        d[i] = s[i];
    }
}

/* builds a font-tagged string and assigns it to a list entry */
GAME_FN(0x48da50, THISCALL, void, sub_48da50, (uint32_t self, uint32_t index, const char *text)) {
    LocalStr b;
    uint32_t n;
    uint32_t old;
    uint32_t total;
    uint32_t destAddr;
    uint32_t p;
    uint32_t edx;
    uint32_t this2;
    uint32_t width;
    uint32_t dataAddr;

    b.flag = (uint8_t)index;
    CALL(RefString_Release, &b, 0);

    n = cstr_len((const char *)STR(0x5ec870, "<FONT color=\"#0000FF\">"));
    if ((CALL(StrBuf_Reserve, &b, n, 1u) & 0xffu) != 0) {
        char *dst = b.data;
        char *dp;
        copy_bytes(dst, (const void *)STR(0x5ec870, "<FONT color=\"#0000FF\">"), n);
        dp = b.data;
        b.len = n;
        dp[n] = '\0';
    }

    {
        const char *s2 = (const char *)CALL(sub_44bab0, index);
        n = cstr_len(s2);
        old = b.len;
        if (GAME_VAR(uint32_t, String_NoPosition) - old <= n) {
            CALL(Xlen_5c1ad6);
        }
        if (n != 0) {
            old = b.len;
            total = old + n;
            if ((CALL(StrBuf_Reserve, &b, total, 0u) & 0xffu) != 0) {
                char *dst;
                old = b.len;
                dst = b.data + old;
                copy_bytes(dst, s2, n);
                CALL(sub_402960, &b, total);
            }
        }
    }

    n = cstr_len((const char *)STR(0x5ec860, "</FONT><BR> "));
    old = b.len;
    if (GAME_VAR(uint32_t, String_NoPosition) - old <= n) {
        CALL(Xlen_5c1ad6);
    }
    if (n != 0) {
        old = b.len;
        total = old + n;
        if ((CALL(StrBuf_Reserve, &b, total, 0u) & 0xffu) != 0) {
            char *dst;
            old = b.len;
            dst = b.data + old;
            copy_bytes(dst, (const void *)STR(0x5ec860, "</FONT><BR> "), n);
            CALL(sub_402960, &b, total);
        }
    }

    n = cstr_len(text);
    old = b.len;
    if (GAME_VAR(uint32_t, String_NoPosition) - old <= n) {
        CALL(Xlen_5c1ad6);
    }
    if (n != 0) {
        old = b.len;
        total = old + n;
        if ((CALL(StrBuf_Reserve, &b, total, 0u) & 0xffu) != 0) {
            char *dst;
            old = b.len;
            dst = b.data + old;
            copy_bytes(dst, text, n);
            CALL(sub_402960, &b, total);
        }
    }

    destAddr = self + 0x198u + (index << 4);
    CALL(String_AssignSub, destAddr, &b, 0u, GAME_VAR(uint32_t, String_NoPosition));

    p = *(uint32_t *)(destAddr + 4u);
    if (p == 0u) {
        p = String_Empty;
    }

    edx = index + index * 2u;
    edx <<= 4;
    edx += index;
    this2 = self + edx * 4u + 0x10u;
    width = ((uint32_t)(-(int32_t)(index != 0u)) & 0xfffffe70u) + 0x1f4u;

    CALL(sub_48c3a0, this2, 0x104u, width, p, 9u - index, 0u);

    dataAddr = (uint32_t)b.data;
    *(uint32_t *)(self + 0x1b8u + index * 4u) = 0x20u;

    if (dataAddr != 0u) {
        uint8_t *dataPtr = (uint8_t *)dataAddr;
        uint8_t ref = *(dataPtr - 1);
        if (ref != 0u && ref != 0xffu) {
            *(dataPtr - 1) = (uint8_t)(ref - 1u);
        } else {
            CALL(Mem_Free, (uint32_t)(dataPtr - 1));
        }
    }
}
