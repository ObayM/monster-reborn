#include "../types/text_layout.h"

/* Fills a style with the game's defaults. */
GAME_FN(0x562ff0, THISCALL, uint32_t, TextStyle_Init, (uint32_t self)) {
    TextStyle *style = (TextStyle *)self;
    uint8_t alloc = (uint8_t)(self >> 24);

    style->unknown_28.alloc = alloc;
    style->unknown_28.first = NULL;
    style->unknown_28.last = NULL;
    style->unknown_28.end = NULL;
    style->unknown_38.alloc = alloc;
    style->unknown_38.first = NULL;
    style->unknown_38.last = NULL;
    style->unknown_38.end = NULL;
    style->unknown_48.alloc = alloc;
    style->unknown_48.first = NULL;
    style->unknown_48.last = NULL;
    style->unknown_48.end = NULL;
    style->vtbl = ADDR(TextStyle_StaticVtable);
    style->font = 0;
    style->base_size = 0x1c;
    style->size = 0x1c;
    style->bold = 0;
    style->unknown_59[0] = 0;
    style->unknown_59[1] = 0;
    style->unknown_59[2] = 0;
    style->color = 0xffffff;
    FIELD(uint32_t, style, 0x14) = 0xffffffff;
    style->width = 0x280;
    style->line_gap = 2;
    style->min_line_height = 0x1e;
    style->line_count = 1;
    style->align = 0;
    style->word_align = 0;
    style->word_gap = 4;
    style->text = NULL;
    style->unknown_6c = 0;
    return self;
}
