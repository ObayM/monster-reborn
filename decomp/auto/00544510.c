#include "../types/std.h"

/* constructs an ArchiveRef node and links it into the source node's ring, sharing its object */
GAME_FN(0x544510, CDECLCALL, void, SharedRef_CopyArchive, (SharedRef *self, SharedRef *src)) {
    if (self == NULL)
        return;

    self->vtbl = ADDR(ArchiveRef_Vtable);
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
}
