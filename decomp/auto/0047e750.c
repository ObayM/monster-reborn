#include "../types/card_album.h"
#include "../pictures.h"

/* helper: slot i of an object whose type the headers do not describe */
static inline uint32_t vtbl_slot(void *o, int i) {
    return ((uint32_t *)*(uint32_t *)o)[i];
}

/* draws the fifty cards of the album page (sliding to the new one while slide runs),
 * marks the card under the pointer and cards not seen yet, then advances the slide */
GAME_FN(0x47e750, THISCALL, void, CardAlbum_DrawCards, (CardAlbum *self, Surface *dest)) {
    int32_t previous_page = self->previous_page;
    int32_t row = 0, row_card = 0, row_y = 0, sweep_y = 0;

    for (;;) {
        int32_t col = 0, col_x = 0, sweep_x = 0;
        do {
            int32_t slide = self->slide;
            int32_t sweep, page;
            uint32_t index;
            if (slide < 0)
                sweep = slide - (sweep_x + sweep_y) / 320 + 0x100;
            else
                sweep = ((sweep_x - sweep_y) - 0xb640) / 320 - slide + 0x100;

            /* above the sweep line the new page shows, below it the old one */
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
            index = (uint32_t)col + ((uint32_t)page + (uint32_t)row + (uint32_t)page * 4u) * 10u;

            if (sweep > 0x20) {
                int32_t old_index = col + (previous_page + row + previous_page * 4) * 10;
                if (old_index >= 0 && old_index < self->count) {
                    Layout *list = CardArt_MiniList;
                    uint32_t old_card = (uint32_t)self->cards[old_index];
                    CALL_THIS(vtbl_slot(list, 3), list, old_card);
                }
            }

            if ((int32_t)index >= 0 && (int32_t)index < self->count) {
                int32_t card = self->cards[index];
                int32_t width, height, half_width, half_height, center_x, center_y, pointed_index;
                uint32_t band;
                if (GAME_VAR(uint8_t, ADDR(Trunk_Cards) + (uint32_t)card * 2) == 0)
                    card = 0;
                width = CardArt_MiniWidth;
                height = CardArt_MiniHeight;
                half_width = width / 2;
                center_x = col_x + half_width + self->grid_x;
                half_height = height / 2;
                center_y = row_y + half_height + self->grid_y;

                band = (uint32_t)sweep & 0x8000003fu;
                if ((int32_t)band < 0)
                    band = ((band - 1) | 0xffffffc0u) + 1;

                if (band != 0) {
                    int32_t width_wave = Math_Cosines[((uint32_t)sweep * 4u) & 0x1ff];
                    int32_t drawn_width = (int32_t)((uint32_t)width_wave * (uint32_t)width) >> 16;
                    int32_t sign = drawn_width >> 31;
                    int32_t size[2];
                    int32_t height_wave;
                    Layout *list;
                    void *art;
                    uint32_t *flags, *pictures;
                    int32_t x, y;
                    size[0] = (drawn_width ^ sign) - sign;
                    size[1] = CardArt_MiniHeight;
                    height_wave = Math_Cosines[((uint32_t)sweep * 4u - 0x80u) & 0x1ff];
                    list = CardArt_MiniList;
                    center_y -= ((int32_t)((uint32_t)height_wave << 5)) >> 16;
                    art = list->list.ref.obj;
                    CALL_THIS(vtbl_slot(art, 0), art, &card);
                    CALL_THIS(vtbl_slot(list, 2), list, card, -1);
                    flags = FIELD(uint32_t *, list, 0x28);
                    flags[card] = 0;
                    y = center_y - size[1] / 2;
                    x = center_x - size[0] / 2;
                    pictures = FIELD(uint32_t *, list, 0x60);
                    CALL_THIS(vtbl_slot(dest, 3), dest, pictures[card * 2 + 1], x, y, 0, &size[0], 0);
                } else {
                    int32_t picture;
                    Layout *list = CardArt_MiniList;
                    void *art;
                    uint32_t *flags, *pictures;
                    int32_t x, y;
                    picture = card;
                    art = list->list.ref.obj;
                    CALL_THIS(vtbl_slot(art, 0), art, &picture);
                    CALL_THIS(vtbl_slot(list, 2), list, picture, -1);
                    flags = FIELD(uint32_t *, list, 0x28);
                    flags[picture] = 0;
                    y = center_y - half_height;
                    x = center_x - half_width;
                    pictures = FIELD(uint32_t *, list, 0x60);
                    CALL_THIS(vtbl_slot(dest, 3), dest, pictures[picture * 2 + 1], x, y, 0, 0, 0);
                    pointed_index = row_card + col;
                    if (self->pointed == pointed_index) {
                        void *frame_art;
                        Layout *frames;
                        list = CardArt_MiniList;
                        picture = card;
                        art = list->list.ref.obj;
                        CALL_THIS(vtbl_slot(art, 0), art, &picture);
                        CALL_THIS(vtbl_slot(list, 2), list, picture, -1);
                        flags = FIELD(uint32_t *, list, 0x28);
                        flags[picture] = 0;
                        pictures = FIELD(uint32_t *, list, 0x60);
                        /* slot 0xac */
                        CALL_THIS(vtbl_slot(dest, 43), dest, pictures[picture * 2 + 1], x, y, 0x40, 0, 0, 0);

                        frame_art = self->pictures.list.ref.obj;
                        picture = 9;
                        CALL_THIS(vtbl_slot(frame_art, 0), frame_art, &picture);
                        frames = &self->pictures;
                        CALL_THIS(vtbl_slot(frames, 2), frames, picture, -1);
                        flags = FIELD(uint32_t *, frames, 0x28);
                        flags[picture] = 0;
                        y = row_y + self->grid_y - 4;
                        x = col_x + self->grid_x - 4;
                        pictures = FIELD(uint32_t *, frames, 0x60);
                        CALL_THIS(vtbl_slot(dest, 2), dest, pictures[picture * 2 + 1], x, y, 0, 0, 0);
                    }
                    if ((GAME_VAR(uint8_t, 0xa53ccd + (uint32_t)card * 2) & 0x40) == 0)
                        CALL_FAST(AT_CardAlbum_DrawNewMark, self, dest, dest, pointed_index);
                }
            }

            sweep_x += 0x1440;
            col++;
            col_x += 0x37;
        } while (sweep_x < 0xca80);

        sweep_y += 0x780;
        row++;
        row_y += 0x57;
        row_card += 10;
        if (sweep_y >= 0x2580)
            break;
    }

    {
        int32_t slide = self->slide;
        int32_t sign = (slide > 0) ? 1 : ((slide >= 0) - 1);
        int32_t moved = slide + (-sign << 3);
        self->slide = moved;
        if (moved == 0 && self->page < 0) {
            self->filter = (self->filter == 0);
            CALL(CardAlbum_BuildList, self);
            CALL(CardAlbum_SetPage, self, 0, 1);
        }
    }
}
