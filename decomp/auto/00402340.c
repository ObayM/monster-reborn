#include "../decomp.h"

typedef struct LocalStr {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];
    uint32_t ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} LocalStr;
_Static_assert(offsetof(LocalStr, ptr) == 4 && offsetof(LocalStr, len) == 8 && offsetof(LocalStr, cap) == 0xc, "LocalStr");

/* constructor: builds a temporary ref-counted string from a C string and passes it to the base init 0x543170 */
GAME_FN(0x402340, THISCALL, uint32_t *, sub_402340_402340, (uint32_t *self, const char *src)) {
    LocalStr s;
    uint32_t len;
    uint32_t i;

    CALL_THIS(0x540e20, self);
    s.alloc = (uint8_t)(uint32_t)src;
    self[0] = 0x5da358;

    len = 0;
    while (src[len] != '\0') len++;

    s.ptr = 0;
    s.len = 0;
    s.cap = 0;
    if ((uint8_t)CALL_THIS(0x402980, &s, len, 1)) {
        char *buf = (char *)s.ptr;
        for (i = 0; i < len; i++) buf[i] = src[i];
        s.len = len;
        ((char *)s.ptr)[len] = '\0';
    }

    CALL_THIS(0x543170, self, &s);

    if (s.ptr != 0) {
        uint8_t *p = (uint8_t *)s.ptr - 1;
        uint8_t c = *p;
        if (c == 0 || c == 0xff) {
            CALL_CDECL(0x54a2d0, p);
        } else {
            *p = (uint8_t)(c - 1);
        }
    }
    return self;
}
