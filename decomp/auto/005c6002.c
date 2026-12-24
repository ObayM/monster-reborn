#include "../decomp.h"

typedef struct StrObj StrObj;
struct StrObj {
    uint32_t *vtbl;   /* 0x00 */
    char *data;       /* 0x04 */
    uint32_t len;     /* 0x08 */
};
_Static_assert(offsetof(StrObj, vtbl) == 0 && offsetof(StrObj, data) == 4 && offsetof(StrObj, len) == 8, "StrObj");

/* copy-constructs a string object from another string object, sharing the data pointer when len is 0 */
GAME_FN(0x5c6002, THISCALL, StrObj *, StrObj_Construct_5c6002, (StrObj *self, StrObj *src)) {
    uint32_t n;

    self->vtbl = (uint32_t *)0x5ddd90;
    self->len = src->len;
    if (src->len == 0) {
        self->data = src->data;
    } else {
        n = CALL_CDECL(0x5c6070, src->data) + 1;
        self->data = (char *)CALL_CDECL(0x54a1d0, n);
        if (self->data != NULL) {
            CALL_CDECL(0x5c91b0, self->data, src->data);
        }
    }
    return self;
}
