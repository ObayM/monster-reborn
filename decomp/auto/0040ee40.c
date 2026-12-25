#include "../types/image_list.h"

/* Destroys every picture in the list and empties it; the vtable call first, so a derived class can react */
GAME_FN(0x40ee40, THISCALL, void, ImageList_FreeAll, (ImageList *self)) {
    VCALL(self, 0x14, 0x7fffffff);
    uint8_t *begin = (uint8_t *)self->images.first;
    OwnedPtr *entry = (OwnedPtr *)begin;
    OwnedPtr *end = (OwnedPtr *)self->images.last;

    for (; entry != end; entry++) {
        if (entry->owns != 0 && entry->ptr != NULL)
            VCALL(entry->ptr, 0, 1);
    }

    self->images.last = begin;
}
