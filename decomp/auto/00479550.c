#include "../types/std.h"

/* copy-constructs a shared-ref node from another: joins the circular share list if the source is sharing */
GAME_FN(0x479550, CDECLCALL, SharedRef *, SharedRef_CopyBadge, (SharedRef *self, SharedRef *src))
{
    if (self == NULL) {
        return self;
    }
    self->vtbl = ADDR(BadgeRef_Vtable);
    if (src->next == NULL) {
        self->next = NULL;
        self->prev = NULL;
    } else {
        self->next = src;
        self->prev = src->prev;
        src->prev->next = self;
        src->prev = self;
    }
    self->obj = src->obj;
    return self;
}
