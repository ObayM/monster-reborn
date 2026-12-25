#include "../types/std.h"

/* copy-constructs a shared-ref array node: joins the owner's share ring if it has one */
GAME_FN(0x479500, CDECLCALL, SharedRef *, SharedRef_CopyArray, (SharedRef *self, SharedRef *owner)) {
    if (self == NULL) {
        return self;
    }
    self->vtbl = ADDR(ArrayRef_Vtable);
    if (owner->next != NULL) {
        self->next = owner;
        self->prev = owner->prev;
        owner->prev->next = self;
        owner->prev = self;
    } else {
        self->next = NULL;
        self->prev = NULL;
    }
    self->obj = owner->obj;
    return self;
}
