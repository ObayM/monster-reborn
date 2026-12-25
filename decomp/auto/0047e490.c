#include "../types/card_album.h"
#include "../pictures.h"

/* draws the animated "new" mark on the grid cell of a card, growing and shrinking */
GAME_FN(0x47e490, THISCALL, uint32_t, CardAlbum_DrawNewMark, (CardAlbum *self, Surface *dest, int32_t index)) {
    int32_t column = index % 10;
    int32_t row = index / 10;

    uint32_t scale = 0x100;
    uint32_t time = (Game_FrameCount * 4) & 0xff;
    if (time < 0x40)
        scale = EASE(time * 2 - 0x80) >> 8;
    else if (time > 0xc0)
        scale = EASE(time * 2 + 0x80) >> 8;

    int32_t cell_width = CardArt_MiniWidth;
    int32_t cell_height = CardArt_MiniHeight;
    Layout *pictures = &self->pictures;

    int slot = 0xa;
    uint32_t strip = picture(pictures, &slot);
    int32_t width;
    VCALL(strip, SURFACE_GET_SIZE, &width, &index);   /* the height comes back in index */

    int32_t frames = FIELD(int32_t, pictures->list.names, 0x54);
    index /= frames;
    uint32_t frame = (Game_FrameCount >> 2) % (uint32_t)frames;
    struct rect part = { 0, frame * (uint32_t)index, width, (frame + 1) * (uint32_t)index };

    int plain = scale == 0x100;
    slot = 0xa;
    strip = picture(pictures, &slot);

    uint32_t y = self->grid_y + cell_height / 2 + (uint32_t)row * 87 - index / 2;
    uint32_t x = self->grid_x + cell_width / 2 - width / 2 + (uint32_t)column * 55;
    if (plain)
        return VCALL(dest, SURFACE_COPY_KEYED, strip, x, y, &part, 0, 0);
    return VCALL(dest, 0x10, strip, x, y, scale, &part, 0, 0);
}
