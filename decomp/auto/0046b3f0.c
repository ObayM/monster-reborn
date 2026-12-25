#include "../types/asset_list.h"
#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../pictures.h"

/* draws the cursor frame over this tile, bobbing while it is the selected one */
GAME_FN(0x46b3f0, THISCALL, void, CardTile_DrawCursor,
    (CardTile *self, Surface *screen, int32_t x, int32_t y, int32_t lift, uint32_t animate)) {
    int32_t number = 2;

    if (DeckTable_SelectedTile == (uint32_t)self) {
        if ((uint8_t)animate != 0) {
            DeckTable_Current->cursor_time += 0x19;
            lift += 4;
        }
        /* the low byte of the cursor time, as a signed number */
        int32_t phase = (int32_t)(((DeckTable *)DeckTable_Current)->cursor_time & 0x800000ff);
        if (phase < 0)
            phase = (int32_t)((((uint32_t)phase - 1) | 0xffffff00) + 1);
        uint32_t angle = ((uint32_t)phase - 0x80) & 0x1ff;
        int32_t bob = (int32_t)((uint32_t)Math_Cosines[angle] << 2);
        if ((int32_t)((uint32_t)bob & 0xffff0000) < 0x30000)
            number = bob >> 16;
        else
            number = 3;
        number += lift;
    }

    int32_t picture = number + 2;
    Layout *pictures = &((DeckTable *)DeckTable_Current)->pictures;
    VCALL(pictures->list.ref.obj, 0, &picture);
    VCALL(pictures, ASSETLIST_USE, picture, 0xffffffff);
    FIELD(int32_t *, pictures, 0x28)[picture] = 0;
    Surface *frame = (Surface *)((OwnedPtr *)pictures->list.images.first)[picture].ptr;

    VCALL(frame, SURFACE_SET_KEY_FROM_PIXEL, 0x14, 0x14);
    int32_t top = y - CardArt_MiniHeight / 2 - 3;
    int32_t left = x - CardArt_MiniWidth / 2 - 3;
    VCALL(screen, SURFACE_COPY_KEYED, frame, left, top, 0, 0, 0);
}
