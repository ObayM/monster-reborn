#include "../decomp.h"

/* a counted string: the text sits in one allocation, refcount says how many objects share it */
typedef struct RefStr RefStr;
struct RefStr {
    void *vtbl;   /* 0x00 */
    char *str;    /* 0x04 */
    int refcount; /* 0x08 */
};
_Static_assert(offsetof(RefStr, vtbl) == 0 && offsetof(RefStr, str) == 4 && offsetof(RefStr, refcount) == 8, "RefStr");

/* makes a counted string holding a copy of the text */
GAME_FN(0x5c5fc5, THISCALL, RefStr *, RefStr_Construct, (RefStr *self, const char **src)) {
    self->vtbl = (void *)ADDR(Exception_Vtable);
    uint32_t length = CALL(Crt_StrLen, *src);
    char *text = (char *)CALL(Mem_Alloc, length + 1);
    self->str = text;
    if (text) CALL(Crt_StrCopy, text, *src);
    self->refcount = 1;
    return self;
}
