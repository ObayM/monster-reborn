#include "../types/text_layout.h"

/* std::vector<int>::operator= written out */
static inline void Ints_Assign(Vector *dst, Vector *src) {
    if (dst == src)
        return;
    uint32_t src_count = src->first ? (src->last - src->first) >> 2 : 0;
    uint32_t dst_count = dst->first ? (dst->last - dst->first) >> 2 : 0;

    if (src_count <= dst_count) {
        uint8_t *copied = (uint8_t *)CALL(Vector_CopyDwords, src->first, src->last, dst->first);
        CALL(Vector8_DestroyNothing, copied, dst->last);
        uint32_t count = CALL(Vector_Size, src);
        dst->last = dst->first + count * 4;
        return;
    }

    uint32_t wanted = CALL(Vector_Size, src);
    uint32_t room = CALL(Vector_Capacity, dst);
    if (wanted > room) {
        CALL(Vector8_DestroyNothing, dst->first, dst->last);
        CALL(Mem_Free, dst->first);
        int32_t count = CALL(Vector_Size, src);
        if (count < 0)
            count = 0;
        uint8_t *memory = (uint8_t *)CALL(Mem_Alloc, count * 4);
        dst->first = memory;
        uint8_t *end = (uint8_t *)CALL(Vector_CopyDwordsTo, src->first, src->last, memory);
        dst->last = end;
        dst->end = end;
    } else {
        uint8_t *first = src->first;
        uint32_t old_count = CALL(Vector_Size, dst);
        uint8_t *middle = first + old_count * 4;
        CALL(Vector_CopyDwords, src->first, middle, dst->first);
        CALL(Vector_CopyDwordsTo, middle, src->last, dst->last);
        uint32_t count = CALL(Vector_Size, src);
        dst->last = dst->first + count * 4;
    }
}

/* makes the style reached so far the one the text starts with. self is the layout's parsing flag, 0x3c4 bytes in */
GAME_FN(0x47be60, THISCALL, uint32_t, JapaneseText_KeepCurrentStyle, (uint8_t *self)) {
    TextLayout *layout = (TextLayout *)(self - 0x3c4);
    TextStyle *start = &layout->start;
    TextStyle *style = &layout->current;

    start->width = style->width;
    start->line_gap = style->line_gap;
    start->min_line_height = style->min_line_height;
    start->word_gap = style->word_gap;
    FIELD(uint32_t, start, 0x14) = FIELD(uint32_t, style, 0x14);
    start->base_size = style->base_size;
    start->font = style->font;
    start->size = style->size;
    start->color = style->color;
    Ints_Assign(&start->unknown_28, &style->unknown_28);
    CALL(Vector_AssignDwords, &start->unknown_38, &style->unknown_38);
    CALL(Vector_AssignDwords, &start->unknown_48, &style->unknown_48);
    /* bold and what follows it, then align, word_align, line_count, text and the last word */
    for (int i = 0; i < 4; i++)
        FIELD(uint8_t, start, 0x58 + i) = FIELD(uint8_t, style, 0x58 + i);
    for (int i = 0; i < 5; i++)
        FIELD(uint32_t, start, 0x5c + 4 * i) = FIELD(uint32_t, style, 0x5c + 4 * i);
    return style->unknown_6c;
}
