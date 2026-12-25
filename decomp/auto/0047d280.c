#include "../types/card_album.h"

/* Draws the picture the layout's shared object points at: clears its entry and hands the picture's surface to the handler */
GAME_FN(0x47d280, THISCALL, uint32_t, AlbumCardInfo_DrawCard, (AlbumCardInfo *self, void *handler))
{
    Layout *pictures = &self->pictures;
    uint32_t index = 0;

    void *shared = pictures->list.ref.obj;
    VCALL(shared, 0, &index);
    VCALL(pictures, 8, index, 0xffffffff);

    FIELD(uint32_t *, pictures, 0x28)[index] = 0;
    void *surface = ((OwnedPtr *)pictures->list.images.first)[index].ptr;

    return VCALL(handler, 0xc, surface, 0, 0, 0, 0, 0);
}
