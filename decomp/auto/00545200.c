#include "../types/font.h"

/* Creates the object's font, draws up to two colored text passes, then restores and deletes the font. */
GAME_FN(0x545200, THISCALL, void, Font_DrawText,
        (Font *self, uint32_t hdc, int32_t x, int32_t y)) {
    const char *face;
    uint32_t hfont;
    uint32_t old_font;
    uint8_t first_pending;

    if (self->text.length == 0)
        return;

    face = self->face.text;
    if (face == NULL)
        face = (const char *)ADDR(String_Empty);

    hfont = WIN32(CreateFontA,
        self->height, 0, 0, 0, self->weight,
        (uint32_t)self->italic, (uint32_t)self->underline, (uint32_t)self->strikeout,
        1u, 0u, 0u, self->quality, 0u, face);
    if (hfont == 0)
        return;

    old_font = WIN32(SelectObject, hdc, hfont);
    first_pending = 1;

    if (self->color1 != 0xffffffffu) {
        uint32_t color = self->color1;
        int32_t ybase = self->offset_y;
        int32_t xbase = self->offset_x;
        int32_t draw_y;
        int32_t draw_x;

        WIN32(SetTextColor, hdc, color);

        if (self->back_color == 0xffffffffu) {
            WIN32(SetBkMode, hdc, 1u);
        } else {
            WIN32(SetBkMode, hdc, 2u);
            WIN32(SetBkColor, hdc, self->back_color);
        }

        first_pending = 0;
        draw_y = (int32_t)((uint32_t)ybase + (uint32_t)y);
        draw_x = (int32_t)((uint32_t)xbase + (uint32_t)x);
        CALL(Font_DrawLines, self, hdc, draw_x, draw_y, (uint32_t)&self->text);
    }

    if (self->color2 != 0xffffffffu) {
        uint32_t back_color = self->back_color;

        if (first_pending) {
            if (back_color == 0xffffffffu) {
                WIN32(SetBkMode, hdc, 1u);
            } else {
                WIN32(SetBkMode, hdc, 2u);
                WIN32(SetBkColor, hdc, back_color);
            }
        } else if (back_color != 0xffffffffu) {
            WIN32(SetBkMode, hdc, 1u);
        }

        WIN32(SetTextColor, hdc, self->color2);
        CALL(Font_DrawLines, self, hdc, x, y, (uint32_t)&self->text);
    }

    WIN32(SelectObject, hdc, old_font);
    WIN32(DeleteObject, hfont);
}
