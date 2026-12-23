#include "../decomp.h"

typedef struct FontDrawObj FontDrawObj;
struct FontDrawObj {
    uint32_t unk00;            /* 0x00 */
    uint32_t unk04;            /* 0x04 */
    uint32_t unk08;            /* 0x08 */
    uint32_t enabled;          /* 0x0c */
    uint32_t unk10;            /* 0x10 */
    uint32_t quality;          /* 0x14 */
    uint32_t color2;           /* 0x18 */
    uint32_t color1;           /* 0x1c */
    uint32_t bgcolor;          /* 0x20 */
    int32_t height;            /* 0x24 */
    uint32_t unk28;            /* 0x28 */
    const char *face;          /* 0x2c */
    uint32_t unk30;            /* 0x30 */
    uint32_t unk34;            /* 0x34 */
    uint32_t unk38;            /* 0x38 */
    int32_t weight;            /* 0x3c */
    uint8_t italic;            /* 0x40 */
    uint8_t underline;         /* 0x41 */
    uint8_t strikeout;         /* 0x42 */
    uint8_t pad43;             /* 0x43 */
    int32_t xoff;              /* 0x44 */
    int32_t yoff;              /* 0x48 */
};
_Static_assert(offsetof(FontDrawObj, unk04) == 0x04 &&
               offsetof(FontDrawObj, enabled) == 0x0c &&
               offsetof(FontDrawObj, quality) == 0x14 &&
               offsetof(FontDrawObj, color2) == 0x18 &&
               offsetof(FontDrawObj, color1) == 0x1c &&
               offsetof(FontDrawObj, bgcolor) == 0x20 &&
               offsetof(FontDrawObj, height) == 0x24 &&
               offsetof(FontDrawObj, face) == 0x2c &&
               offsetof(FontDrawObj, weight) == 0x3c &&
               offsetof(FontDrawObj, italic) == 0x40 &&
               offsetof(FontDrawObj, underline) == 0x41 &&
               offsetof(FontDrawObj, strikeout) == 0x42 &&
               offsetof(FontDrawObj, xoff) == 0x44 &&
               offsetof(FontDrawObj, yoff) == 0x48,
               "FontDrawObj");


/* Creates the object's font, draws up to two colored text passes, then restores and deletes the font. */
GAME_FN(0x545200, THISCALL, void, Font_DrawText_545200,
        (FontDrawObj *self, uint32_t hdc, int32_t x, int32_t y)) {
    const char *face;
    uint32_t hfont;
    uint32_t oldobj;
    uint8_t first_pending;

    if (self->enabled == 0) {
        return;
    }

    face = self->face;
    if (face == (const char *)0) {
        face = (const char *)0x5da40c;
    }

    hfont = CALL_STD(GAME_VAR(uint32_t, 0x5da028), 
        self->height, 0, 0, 0, self->weight,
        (uint32_t)self->italic, (uint32_t)self->underline, (uint32_t)self->strikeout,
        1u, 0u, 0u, self->quality, 0u, face);

    if (hfont == 0) {
        return;
    }

    oldobj = CALL_STD(GAME_VAR(uint32_t, 0x5da048), hdc, hfont);
    first_pending = 1;

    if (self->color1 != 0xffffffffu) {
        uint32_t color = self->color1;
        int32_t ybase = self->yoff;
        int32_t xbase = self->xoff;
        int32_t draw_y;
        int32_t draw_x;

        CALL_STD(GAME_VAR(uint32_t, 0x5da030), hdc, color);

        if (self->bgcolor == 0xffffffffu) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da02c), hdc, 1u);
        } else {
            CALL_STD(GAME_VAR(uint32_t, 0x5da02c), hdc, 2u);
            CALL_STD(GAME_VAR(uint32_t, 0x5da050), hdc, self->bgcolor);
        }

        first_pending = 0;
        draw_y = (int32_t)((uint32_t)ybase + (uint32_t)y);
        draw_x = (int32_t)((uint32_t)xbase + (uint32_t)x);
        CALL_THIS(0x545570, self, hdc, draw_x, draw_y, (uint32_t)&self->unk04);
    }

    if (self->color2 != 0xffffffffu) {
        uint32_t bgcolor = self->bgcolor;

        if (first_pending) {
            if (bgcolor == 0xffffffffu) {
                CALL_STD(GAME_VAR(uint32_t, 0x5da02c), hdc, 1u);
            } else {
                CALL_STD(GAME_VAR(uint32_t, 0x5da02c), hdc, 2u);
                CALL_STD(GAME_VAR(uint32_t, 0x5da050), hdc, bgcolor);
            }
        } else if (bgcolor != 0xffffffffu) {
            CALL_STD(GAME_VAR(uint32_t, 0x5da02c), hdc, 1u);
        }

        CALL_STD(GAME_VAR(uint32_t, 0x5da030), hdc, self->color2);
        CALL_THIS(0x545570, self, hdc, x, y, (uint32_t)&self->unk04);
    }

    CALL_STD(GAME_VAR(uint32_t, 0x5da048), hdc, oldobj);
    CALL_STD(GAME_VAR(uint32_t, 0x5da03c), hfont);
}
