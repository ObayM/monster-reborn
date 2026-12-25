#include "../decomp.h"

typedef struct StrObj StrObj;
struct StrObj {
    uint32_t *vtbl;   /* 0x00 */
    char *data;       /* 0x04 */
    uint32_t len;     /* 0x08 */
};
_Static_assert(offsetof(StrObj, vtbl) == 0 && offsetof(StrObj, data) == 4 && offsetof(StrObj, len) == 8, "StrObj");

/* copy-constructs a string object from another string object, sharing the data pointer when len is 0 */
GAME_FN(0x5c6002, THISCALL, StrObj *, StrObj_Construct, (StrObj *self, StrObj *src)) {
    uint32_t n;

    self->vtbl = (uint32_t *)ADDR(Exception_Vtable);
    self->len = src->len;
    if (src->len == 0) {
        self->data = src->data;
    } else {
        n = CALL(Crt_StrLen, src->data) + 1;
        self->data = (char *)CALL(Mem_Alloc, n);
        if (self->data != NULL) {
            CALL(Crt_StrCopy, self->data, src->data);
        }
    }
    return self;
}
