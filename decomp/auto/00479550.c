#include "../decomp.h"

/* copy-constructs a shared-ref node from another: joins the circular share list if the source is sharing */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;        /* 0x00 */
    void **obj;         /* 0x04 */
    SharedRef *next;    /* 0x08 */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x479550, CDECLCALL, SharedRef *, SharedRef_CopyBadge, (SharedRef *self, SharedRef *src)) {
    if (self == NULL) {
        return self;
    }
    self->vtbl = (void **)ADDR(BadgeRef_Vtable);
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
