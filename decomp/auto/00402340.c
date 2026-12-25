#include "../decomp.h"

/* constructor: stores vtable, builds a temporary ref-counted string from a C string, passes it to base init */
typedef struct LocalStr {
    uint32_t tag;   /* 0x00  only the low byte is set by the original */
    uint32_t ptr;   /* 0x04 */
    uint32_t len;   /* 0x08 */
    uint32_t cap;   /* 0x0c */
} LocalStr;
_Static_assert(offsetof(LocalStr, ptr) == 4 && offsetof(LocalStr, len) == 8 &&
               offsetof(LocalStr, cap) == 0xc && sizeof(LocalStr) == 0x10, "LocalStr");

/* a file from Mege, opened by name */
GAME_FN(0x402340, THISCALL, uint32_t *, DataFile_Init, (uint32_t *self, const char *src)) {
    LocalStr s = {0};
    uint32_t len;
    uint32_t i;

    CALL(GameFile_Construct, self);
    s.tag = (uint32_t)(uint8_t)(uint32_t)src;
    self[0] = ADDR(DataFile_Vtable);

    len = 0;
    while (src[len] != '\0') len++;

    s.ptr = 0;
    s.len = 0;
    s.cap = 0;
    if ((uint8_t)CALL(String_Reserve, &s, len, 1)) {
        char *buf = (char *)s.ptr;
        for (i = 0; i < len; i++) buf[i] = src[i];
        s.len = len;
        ((char *)s.ptr)[len] = '\0';
    }

    CALL(GameFile_LoadInSearchPaths, self, &s);

    if (s.ptr != 0) {
        uint8_t *p = (uint8_t *)s.ptr - 1;
        uint8_t c = *p;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p);
        } else {
            *p = (uint8_t)(c - 1);
        }
    }
    return self;
}
