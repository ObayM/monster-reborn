#include "../types/asset_list.h"
#include "../types/card_album.h"
#include "../pictures.h"

/* ImageList_Get written out: has the picture loaded and notes that it was just used */
static inline Surface *Layout_Picture(Layout *layout, int32_t *index) {
    void *loader = layout->list.ref.obj;
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
    return ((OwnedPtr *)layout->list.images.first)[*index].ptr;
}

/* draws the fifty cards of the album page (sliding to the new one while slide runs),
 * marks the card under the pointer and cards not seen yet, then advances the slide */
GAME_FN(0x47e750, THISCALL, void, CardAlbum_DrawCards, (CardAlbum *self, Surface *dest)) {
    int32_t previous_page = self->previous_page;
    uint8_t *trunk = (uint8_t *)&Trunk_Cards;
    /* sweep_x and sweep_y are the card's distance across and down the page for the wipe */
    int32_t row = 0, row_place = 0, row_y = 0, sweep_y = 0;
    for (;;) {
        int32_t col = 0, col_x = 0, sweep_x = 0;
        do {
            int32_t slide = self->slide;
            int32_t sweep;
            if (slide < 0)
                sweep = slide - (sweep_x + sweep_y) / 320 + 0x100;
            else
                sweep = (sweep_x - sweep_y - 0xb640) / 320 - slide + 0x100;

            /* above the sweep line the new page shows, below it the old one */
            int32_t page;
            if (sweep > 0x40) {
                sweep = 0x40;
                page = self->page;
            } else if (sweep < 0) {
                sweep = 0;
                page = previous_page;
            } else if (sweep >= 0x20) {
                page = self->page;
            } else {
                page = previous_page;
            }
            int32_t index = (page + row + page * 4) * 10 + col;
            if (sweep > 0x20) {
                int32_t old_index = (previous_page + row + previous_page * 4) * 10 + col;
                if (old_index >= 0 && old_index < self->count) {
                    Layout *list = CardArt_MiniList;
                    VCALL(list, ASSETLIST_UNLOAD, self->cards[old_index]);
                }
            }

            if (index >= 0 && index < self->count) {
                int32_t card = self->cards[index];
                if (trunk[card * 2] == 0)
                    card = 0;
                int32_t width = CardArt_MiniWidth;
                int32_t height = CardArt_MiniHeight;
                int32_t center_x = col_x + width / 2 + self->grid_x;
                int32_t center_y = row_y + height / 2 + self->grid_y;

                if (sweep % 0x40 != 0) {
                    /* half turned: squeezed and lifted */
                    struct { int32_t width, height; } size;
                    int32_t turned = (Math_Cosines[(sweep * 4) & 0x1ff] * width) >> 16;
                    size.width = (turned ^ (turned >> 31)) - (turned >> 31);
                    size.height = CardArt_MiniHeight;
                    center_y -= (Math_Cosines[(sweep * 4 - 0x80) & 0x1ff] * 32) >> 16;
                    Surface *picture = Layout_Picture(CardArt_MiniList, &card);
                    VCALL(dest, SURFACE_DRAW, picture, center_x - size.width / 2, center_y - size.height / 2, 0, &size, 0);
                } else {
                    int32_t number = card;
                    Surface *picture = Layout_Picture(CardArt_MiniList, &number);
                    int32_t x = center_x - width / 2;
                    int32_t y = center_y - height / 2;
                    VCALL(dest, SURFACE_DRAW, picture, x, y, 0, 0, 0);

                    int32_t place = row_place + col;
                    if (self->pointed == place) {
                        number = card;
                        picture = Layout_Picture(CardArt_MiniList, &number);
                        VCALL(dest, SURFACE_ADD_MIX, picture, x, y, 0x40, 0, 0, 0);

                        number = 9;
                        picture = Layout_Picture(&self->pictures, &number);
                        VCALL(dest, SURFACE_COPY_KEYED, picture, col_x + self->grid_x - 4, row_y + self->grid_y - 4,
                              0, 0, 0);
                    }
                    if ((trunk[card * 2 + 1] & 0x40) == 0)
                        CALL_FAST(AT_CardAlbum_DrawNewMark, self, dest, dest, place);
                }
            }
            sweep_x += 0x1440;
            col++;
            col_x += 0x37;
        } while (sweep_x < 0xca80);
        sweep_y += 0x780;
        row++;
        row_y += 0x57;
        row_place += 10;
        if (sweep_y >= 0x2580)
            break;
    }

    int32_t slide = self->slide;
    int32_t direction = slide > 0 ? 1 : (slide >= 0) - 1;
    int32_t moved = slide + (-direction << 3);
    self->slide = moved;
    if (moved == 0 && self->page < 0) {
        self->filter = !self->filter;
        CALL(CardAlbum_BuildList, self);
        CALL(CardAlbum_SetPage, self, 0, 1);
    }
}
