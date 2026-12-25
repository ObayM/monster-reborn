#include "../decomp.h"

typedef struct LocStr {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];
    uint8_t *ptr;       /* 0x04 */
    uint32_t len;       /* 0x08 */
    uint32_t cap;       /* 0x0c */
} LocStr;
_Static_assert(offsetof(LocStr, ptr) == 4 && offsetof(LocStr, len) == 8 && offsetof(LocStr, cap) == 0xc, "LocStr");

/* copy-constructs a refcounted string into out using allocator byte from src, appending data of param_3 */
GAME_FN(0x40eed0, CDECLCALL, uint32_t, StrCopyAppend_40eed0, (uint8_t *out, uint8_t *alloc, uint32_t *src)) {
    LocStr loc;
    uint32_t n, newlen;
    uint8_t *p;
    loc.alloc = *alloc;
    loc.ptr = 0;
    loc.len = 0;
    loc.cap = 0;
    CALL(String_AssignSub, &loc, alloc, 0, GAME_VAR(uint32_t, String_NoPosition));
    n = src[2];
    if (n == 0xffffffffu) n = 0xffffffffu;
    if (!((0xffffffffu - loc.len) > n)) {
        CALL(Xlen_5c1ad6);
    }
    if (n > 0) {
        newlen = loc.len + n;
        if ((uint8_t)CALL(StrBuf_Reserve, &loc, newlen, 0) != 0) {
            const uint8_t *s = (const uint8_t *)src[1];
            uint8_t *d;
            uint32_t i;
            if (s == 0) s = (const uint8_t *)String_Empty;
            d = loc.ptr + loc.len;
            for (i = 0; i < n; i++) d[i] = s[i];
            loc.len = newlen;
            loc.ptr[newlen] = 0;
        }
    }
    *out = loc.alloc;
    FIELD(uint32_t, out, 4) = 0;
    FIELD(uint32_t, out, 8) = 0;
    FIELD(uint32_t, out, 0xc) = 0;
    CALL(String_AssignSub, out, &loc, 0, GAME_VAR(uint32_t, String_NoPosition));
    p = loc.ptr;
    if (p != 0) {
        uint8_t c = p[-1];
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            p[-1] = (uint8_t)(c - 1);
        }
    }
    return (uint32_t)out;
}
