#include "../decomp.h"

/* std::string (VC6) _Copy(n): allocate a bigger buffer, copy the text over, release the old buffer, adopt the new one */
typedef struct StdString StdString;
struct StdString {
    uint8_t alloc;      /* 0x00 */
    uint8_t pad[3];
    uint8_t *ptr;       /* 0x04  ptr[-1] is the refcount byte */
    uint32_t len;       /* 0x08 */
    uint32_t res;       /* 0x0c */
};
_Static_assert(offsetof(StdString, ptr) == 4 && offsetof(StdString, len) == 8 && offsetof(StdString, res) == 0xc, "StdString");

/* The original jumps into a tail at 0x402b20 that lives in its own stack frame. That tail calls either
   operator delete (inlined _Tidy) or _Tidy(true) itself. Read the call target out of the tail's code:
   returns 1 for delete (cdecl, 1 arg), 2 for _Tidy (thiscall, arg 1), 0 if not found. */
static int FindTailCall_402aa0(uint32_t *target) {
    const uint8_t *p = (const uint8_t *)0x402b20;
    int i;
    for (i = 5; i < 0xa0; i++) {
        if (p[i] != 0xE8)
            continue;
        if (p[i - 1] >= 0x50 && p[i - 1] <= 0x57 &&
            ((p[i + 5] == 0x83 && p[i + 6] == 0xC4 && p[i + 7] == 0x04) || p[i + 5] == 0x59)) {
            *target = 0x402b20 + (uint32_t)i + 5 + *(const uint32_t *)(p + i + 1);
            return 1;
        }
        if ((p[i - 2] == 0x6A && p[i - 1] == 0x01) ||
            (p[i - 4] == 0x6A && p[i - 3] == 0x01 && p[i - 2] == 0x8B)) {
            *target = 0x402b20 + (uint32_t)i + 5 + *(const uint32_t *)(p + i + 1);
            return 2;
        }
    }
    *target = 0;
    return 0;
}

GAME_FN(0x402aa0, THISCALL, void, String_Copy_402aa0, (StdString *self, uint32_t n)) {
    uint32_t ns = n | 0x1f;
    int32_t sz;
    uint8_t *s;
    uint32_t i, olen, fn;
    int kind;

    if (ns > 0xfffffffd) {
        ns = n;
    }
    sz = (int32_t)(ns + 2);
    if (sz < 0) {
        sz = 0;
    }
    s = (uint8_t *)CALL_CDECL(0x54a1d0, sz);

    if (self->len != 0) {
        for (i = 0; i < self->len; i++) {
            s[1 + i] = self->ptr[i];
        }
    }
    olen = self->len;

    kind = FindTailCall_402aa0(&fn);
    if (kind == 2) {
        CALL_THIS(fn, self, 1);
    } else {
        if (self->ptr != NULL) {
            uint8_t rc = self->ptr[-1];
            if (rc == 0 || rc == 0xff) {
                CALL_CDECL(fn, self->ptr - 1);
            } else {
                self->ptr[-1] = (uint8_t)(rc - 1);
            }
        }
        self->ptr = NULL;
        self->len = 0;
        self->res = 0;
    }

    self->ptr = s + 1;
    s[0] = 0;
    self->res = ns;
    self->len = olen;
    self->ptr[olen] = 0;
}
