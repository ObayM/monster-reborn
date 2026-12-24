#include "../decomp.h"

/* constructs a reference-counted string: stores the vtable, copies the source string into a pool allocation, refcount = 1 */
typedef struct RefStr RefStr;
struct RefStr {
    void *vtbl;   /* 0x00 */
    char *str;    /* 0x04 */
    int refcount; /* 0x08 */
};
_Static_assert(offsetof(RefStr, vtbl) == 0 && offsetof(RefStr, str) == 4 && offsetof(RefStr, refcount) == 8, "RefStr");

GAME_FN(0x5c5fc5, THISCALL, RefStr *, RefStr_Construct_5c5fc5, (RefStr *self, const char **src)) {
    uint32_t len;
    char *buf;

    self->vtbl = (void *)0x5ddd90;
    len = CALL_CDECL(0x5c6070, *src);
    buf = (char *)CALL_CDECL(0x54a1d0, len + 1);
    self->str = buf;
    if (buf != NULL) {
        const char *s = *src;
        CALL_CDECL(0x5c91b0, buf, s);
    }
    self->refcount = 1;
    return self;
}
