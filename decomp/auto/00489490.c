#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/screen.h"

/* ImageList_Get written out: has the picture loaded and notes that it was just used */
static Surface *Title_Picture(TitleScreen *self, int32_t *index) {
    Layout *layout = &self->pictures;
    void *loader = layout->list.ref.obj;
    VCALL(loader, 0, index);
    VCALL(layout, ASSETLIST_USE, *index, -1);
    ((int32_t *)((AssetList *)layout)->age.data)[*index] = 0;
    return ((OwnedPtr *)layout->list.images.first)[*index].ptr;
}

/* the position that comes with a name in the layout file, as x * 1000 + y */
static inline int32_t Layout_Position(Layout *layout, int32_t index) {
    return ((AssetList *)layout)->entries[index].priority;
}

/* Draws the sub menu that item belongs to: 0 to 4 the first, 5 to 9 the second (with the stage level under it),
 * 10 and 11 the third. An alpha other than 0x100 fades it as a whole */
GAME_FN(0x489490, THISCALL, uint32_t, TitleScreen_DrawSubMenu,
        (TitleScreen *self, Surface *target, int32_t item, uint32_t alpha)) {
    int32_t index;
    int32_t title = 0; /* the picture with the sub menu's heading, 0 for the third one */
    if (item >= -1 && item % 100 < 5) {
        title = 7;
    } else if (item >= -2 && item % 100 < 10) {
        title = 0xe;
        item -= 5;
    }

    if (title == 0) {
        int32_t position = Layout_Position(&self->pictures, 0x22);
        int32_t choice = item - 10;
        if (self->state == 9)
            alpha = (self->time & 8) ? 0xff : 0x100;

        if (alpha == 0x100) {
            alpha = 0x22;
            Surface *picture = Title_Picture(self, &alpha);
            VCALL(target, SURFACE_DRAW, picture, position / 1000, position % 1000, 0, 0, 0);

            if (choice >= 0 && choice < 2) {
                alpha = choice + 0x23;
                int32_t offset = Layout_Position(&self->pictures, alpha) + Layout_Position(&self->pictures, 0x22);
                picture = Title_Picture(self, &alpha);
                VCALL(target, SURFACE_DRAW, picture, offset / 1000, offset % 1000, 0, 0, 0);
            }
        } else {
            index = 0x22;
            Surface *picture = Title_Picture(self, &index);
            VCALL(target, 0x18, picture, position / 1000, position % 1000, alpha, 0, 0, 0);
        }
    } else {
        AssetEntry *names = ((AssetList *)&self->pictures)->entries; /* not read again after the calls below */
        int32_t position = names[title].priority;
        if (alpha != 0x100) {
            index = title;
            Surface *picture = Title_Picture(self, &index);
            VCALL(target, 0x18, picture, position / 1000, position % 1000, alpha, 0, 0, 0);
        } else {
            index = title;
            Surface *picture = Title_Picture(self, &index);
            VCALL(target, SURFACE_DRAW, picture, position / 1000, position % 1000, 0, 0, 0);

            if (item >= 0 && item < 5) {
                uint32_t lit = TitleScreen_SubMenuIds[(uint32_t)self->unknown_1c / 3 % 10] + title + 1;
                if (self->state == 9)
                    lit = ((~(uint32_t)self->time >> 4) & 1) + title + 5;

                /* a fifth of the highlight picture, the row of this item */
                int32_t lit_position = names[title + 1].priority;
                index = lit;
                Surface *lit_picture = Title_Picture(self, &index);
                struct { int32_t left, top, right, bottom; } part;
                part.left = lit_picture->clip_left;
                part.right = lit_picture->clip_right;
                int32_t height = lit_picture->clip_bottom;
                part.top = height * item / 5;
                part.bottom = part.top + height / 5;

                index = lit;
                lit_picture = Title_Picture(self, &index);
                VCALL(target, SURFACE_DRAW, lit_picture, lit_position / 1000, lit_position % 1000 + part.top, &part, 0, 0);
            }

            if (title == 0xe && self->state != 5 && self->state != 6) {
                /* one mark per level, the last one animated while the level differs from the previous one */
                int32_t level = Level_Current + Level_Stage * 2;
                int32_t previous = Level_Previous + Level_Stage * 2;
                int32_t marks = (level >= 9 ? 9 : level) - (level > previous);

                int32_t first = Layout_Position(&self->pictures, 0x1b);
                int32_t spacing = Layout_Position(&self->pictures, 0x1c);
                int32_t x = first / 1000;
                for (int32_t i = 0; i < marks; i++, x += spacing) {
                    index = 0x1b;
                    picture = Title_Picture(self, &index);
                    VCALL(target, 0x4c, picture, x, first % 1000, 0, 0, 0);
                }

                int32_t time = self->time;
                int32_t fade = time * 4;
                if (fade > 0x100 || self->state != 3)
                    fade = 0x100;

                level = Level_Current + Level_Stage * 2;
                previous = Level_Previous + Level_Stage * 2;
                if (level < previous) {
                    int32_t wave = EASE(fade / 2);
                    alpha = ((~(uint32_t)time >> 4) & 1) + 0x1c;
                    picture = Title_Picture(self, &alpha);
                    int32_t rest = 0x100 - fade;
                    VCALL(target, SURFACE_DRAW_FADED, picture, first / 1000 + spacing * marks,
                          ((0x10000 - wave) >> 12) + first % 1000, rest, 0, 0, 0);

                    int32_t word = Layout_Position(&self->pictures, 0x20);
                    alpha = 0x20;
                    picture = Title_Picture(self, &alpha);
                    VCALL(target, SURFACE_DRAW_FADED, picture, word / 1000 + rest / 2, word % 1000, fade, 0, 0, 0);
                } else if (level > previous) {
                    int32_t mark = 0x1b;
                    if (time < 0x100)
                        mark = ((~(uint32_t)time >> 4) & 1) + 0x1e;
                    int32_t wave = EASE(fade - 0x80);
                    alpha = mark;
                    picture = Title_Picture(self, &alpha);
                    VCALL(target, SURFACE_DRAW_FADED, picture, first / 1000 + spacing * marks, first % 1000 - (wave >> 13), fade,
                          0, 0, 0);

                    int32_t word = Layout_Position(&self->pictures, 0x21);
                    alpha = 0x21;
                    picture = Title_Picture(self, &alpha);
                    VCALL(target, SURFACE_DRAW_FADED, picture, word / 1000 + (0x100 - fade) / 2, word % 1000, fade, 0, 0, 0);
                }
            }
        }
    }
    return ++self->unknown_1c;
}
