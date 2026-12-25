#include "../decomp.h"

typedef struct StrObj StrObj;
struct StrObj {
    uint32_t *vtbl;   /* 0x00 */
    char *data;       /* 0x04 */
    uint32_t len;     /* 0x08 */
};
_Static_assert(offsetof(StrObj, vtbl) == 0 && offsetof(StrObj, data) == 4 && offsetof(StrObj, len) == 8, "StrObj");

/* copies a string object; with no text of its own it shares the source's pointer */
GAME_FN(0x5c6002, THISCALL, StrObj *, StrObj_Construct, (StrObj *self, StrObj *src)) {
    self->vtbl = (uint32_t *)ADDR(Exception_Vtable);
    self->len = src->len;
    if (src->len == 0) {
        self->data = src->data;
    } else {
        self->data = (char *)CALL(Mem_Alloc, CALL(Crt_StrLen, src->data) + 1);
        if (self->data) CALL(Crt_StrCopy, self->data, src->data);
    }
    return self;
}
