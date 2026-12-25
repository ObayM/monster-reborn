#include "../types/image_list.h"

/* Grows or shrinks the vector of pictures in self->images to self->count, destroying the objects that fall off */
GAME_FN(0x40ed40, THISCALL, void, ImageList_Resize, (ImageList *self)) {
    OwnedPtr tmp;
    tmp.owns = 0;
    tmp.ptr = NULL;

    uint32_t count = self->count;
    uint8_t *begin = (uint8_t *)self->images.first;
    uint32_t size = begin == NULL ? 0 : (uint32_t)((int32_t)((uint8_t *)self->images.last - begin) >> 3);

    if (size < count) {
        CALL(Vector_InsertOwnedPtr, &self->images, self->images.last, count - size, (char *)&tmp);
    } else if (begin != NULL) {
        OwnedPtr *last = (OwnedPtr *)self->images.last;
        if (count < (uint32_t)((int32_t)((uint8_t *)last - begin) >> 3)) {
            OwnedPtr *new_last = (OwnedPtr *)(begin + count * 8);
            for (OwnedPtr *entry = new_last; entry != last; entry++) {
                if (entry->owns != 0 && entry->ptr != NULL)
                    VCALL(entry->ptr, 0, 1);
            }
            self->images.last = (uint8_t *)new_last;
        }
    }

    if (tmp.owns != 0 && tmp.ptr != NULL)
        VCALL(tmp.ptr, 0, 1);
}
