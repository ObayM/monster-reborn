#include "../decomp.h"

/* constructs a SharedRef-style node: joins the circular share list of src if it is sharing, and copies src's object pointer */
typedef struct ShRef ShRef;
struct ShRef {
    uint32_t vtbl;   /* 0x00 */
    uint32_t obj;    /* 0x04 */
    ShRef *next;     /* 0x08 */
    ShRef *prev;     /* 0x0c */
};
_Static_assert(offsetof(ShRef, obj) == 4 && offsetof(ShRef, next) == 8 && offsetof(ShRef, prev) == 0xc, "ShRef");

GAME_FN(0x4830d0, CDECLCALL, ShRef *, SharedRef_CopyKey, (ShRef *self, ShRef *src)) {
    if (self == NULL) {
        return self;
    }
    self->vtbl = ADDR(RegKeyRef_Vtable);
    if (src->next != NULL) {
        self->next = src;
        self->prev = src->prev;
        src->prev->next = self;
        src->prev = self;
        self->obj = src->obj;
        return self;
    }
    self->next = NULL;
    self->prev = NULL;
    self->obj = src->obj;
    return self;
}
