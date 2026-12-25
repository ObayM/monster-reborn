#include "../types/card_album.h"

/* picks a frame of an animated strip and draws it in the grid cell for index, stretched by a sine pulse */
GAME_FN(0x47e490, THISCALL, uint32_t, CardAlbum_DrawNewMark, (CardAlbum *self, Surface *dest, int32_t index)) {
    int32_t col = index % 10;
    int32_t row = index / 10;

    uint32_t scale = 0x100u;
    uint32_t t = (Game_FrameCount * 4u) & 0xffu;
    if (t < 0x40u)
        scale = GAME_VAR(int32_t, ADDR(Math_Cosines) + ((t + t - 0x80u) & 0x1ffu) * 4u) >> 8;
    else if (t > 0xc0u)
        scale = GAME_VAR(int32_t, ADDR(Math_Cosines) + ((t + t + 0x80u) & 0x1ffu) * 4u) >> 8;

    int32_t cell_width = CardArt_MiniWidth;
    int32_t cell_height = CardArt_MiniHeight;
    Layout *strip = &self->pictures;
    void *pool = self->pictures.list.ref.obj;

    uint32_t slot = 0xa;
    CALL_THIS((*(uint32_t **)pool)[0], pool, &slot);
    CALL_THIS((*(uint32_t **)strip)[2], strip, slot, 0xffffffffu);
    FIELD(uint32_t *, self, 0x3a4)[slot] = 0u;

    void *image = ((OwnedPtr *)self->pictures.list.images.first)[slot].ptr;
    int32_t width;
    VCALL(image, SURFACE_GET_SIZE, &width, &index);   /* the height comes back in index */

    int32_t frames = FIELD(int32_t, self->pictures.list.names, 0x54);
    index /= frames;
    uint32_t frame = (Game_FrameCount >> 2) % (uint32_t)frames;
    uint32_t rect[4];
    rect[0] = 0;
    rect[1] = frame * (uint32_t)index;
    rect[2] = width;
    rect[3] = (frame + 1u) * (uint32_t)index;

    int plain = scale == 0x100u;
    slot = 0xa;
    pool = self->pictures.list.ref.obj;
    CALL_THIS((*(uint32_t **)pool)[0], pool, &slot);
    CALL_THIS((*(uint32_t **)strip)[2], strip, slot, 0xffffffffu);
    FIELD(uint32_t *, self, 0x3a4)[slot] = 0u;

    Surface *target = dest;
    uint32_t *vt = *(uint32_t **)target;
    uint32_t y = self->grid_y + cell_height / 2 + (uint32_t)row * 87u - index / 2;
    uint32_t x = self->grid_x + cell_width / 2 - width / 2 + (uint32_t)col * 55u;
    image = ((OwnedPtr *)self->pictures.list.images.first)[slot].ptr;

    if (plain)
        return CALL_THIS(vt[2], target, image, x, y, rect, 0u, 0u);
    return CALL_THIS(vt[4], target, image, x, y, scale, rect, 0u, 0u);
}
