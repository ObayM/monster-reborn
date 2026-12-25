#include "../types/card_album.h"

/* The same draw, but always the fourth picture of the layout, drawn as one row of the frame */
GAME_FN(0x47d2e0, THISCALL, uint32_t, AlbumCardInfo_DrawFrameRow, (AlbumCardInfo *self, void *handler, uint32_t unused))
{
    Layout *pictures = &self->pictures;
    uint32_t index = 3;
    void *shared = pictures->list.ref.obj;
    uint32_t position = ((uint32_t *)(uintptr_t)pictures->list.names)[3 * 2 + 1];

    VCALL(shared, 0, &index);
    VCALL(pictures, 8, index, 0xffffffff);

    FIELD(uint32_t *, pictures, 0x28)[index] = 0;

    uint32_t height = self->info.bottom - self->info.unknown_1b8 - 1;
    void *surface = ((OwnedPtr *)pictures->list.images.first)[index].ptr;

    return VCALL(handler, 0xc, surface, position, height, 0, 0, 0);
}
