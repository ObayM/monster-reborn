#include "../types/std.h"

/* copies a shared reference: links it into src's ring of sharers if src is sharing, and copies src's object pointer */
GAME_FN(0x4830d0, CDECLCALL, SharedRef *, SharedRef_CopyKey, (SharedRef *self, SharedRef *src)) {
    if (self == NULL) {
        return self;
    }
    self->vtbl = ADDR(RegKeyRef_Vtable);
    if (src->next != NULL) {
        self->next = src;
        self->prev = src->prev;
        src->prev->next = self;
        src->prev = self;
    } else {
        self->next = NULL;
        self->prev = NULL;
    }
    self->obj = src->obj;
    return self;
}
