#include "../types/image_list.h"

/* Clears an 8-byte entry and invokes the virtual deleting destructor of its object if present */
GAME_FN(0x40ED00, THISCALL, uint32_t, ImageList_Free, (ImageList *self, uint32_t index))
{
    OwnedPtr *entry = (OwnedPtr *)self->images.first + index;
    uint8_t present = entry->owns;

    entry->owns = 0;

    if (present == 0) {
        entry->ptr = NULL;
        return 0;
    }

    void *object = entry->ptr;
    entry->ptr = NULL;

    if (object != NULL)
        VCALL(object, 0, 1);

    return 0;
}
