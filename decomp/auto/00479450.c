#include "../types/std.h"

/* copy-constructs a shared-ref tile node: joins the source's share ring if it has one */
GAME_FN(0x479450, CDECLCALL, SharedRef *, SharedRef_CopyTile, (SharedRef *self, SharedRef *src)) {
    if (self == NULL) {
        return self;
    }
    self->vtbl = ADDR(TileRef_Vtable);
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
