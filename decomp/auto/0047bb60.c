#include "../types/text_layout.h"

/* std::vector<int>::operator= written out */
static inline void Ints_Assign(Vector *dst, Vector *src) {
    if (dst == src)
        return;
    uint32_t src_count = src->first ? (src->last - src->first) >> 2 : 0;
    uint32_t dst_count = dst->first ? (dst->last - dst->first) >> 2 : 0;

    if (src_count <= dst_count) {
        uint8_t *copied = (uint8_t *)CALL(Vector_CopyDwords, src->first, src->last, dst->first);
        CALL_THIS(AT_Vector8_DestroyNothing, dst, copied, dst->last);
        uint32_t count = CALL(Vector_Size, src);
        dst->last = dst->first + count * 4;
        return;
    }

    uint32_t wanted = CALL(Vector_Size, src);
    uint32_t room = CALL(Vector_Capacity, dst);
    if (wanted > room) {
        CALL_THIS(AT_Vector8_DestroyNothing, dst, dst->first, dst->last);
        CALL(Mem_Free, dst->first);
        int32_t count = CALL(Vector_Size, src);
        if (count < 0)
            count = 0;
        uint8_t *memory = (uint8_t *)CALL(Mem_Alloc, count * 4);
        dst->first = memory;
        uint8_t *end = (uint8_t *)CALL_THIS(AT_Vector_CopyDwordsTo, dst, src->first, src->last, memory);
        dst->last = end;
        dst->end = end;
    } else {
        uint8_t *first = src->first;
        uint32_t old_count = CALL(Vector_Size, dst);
        uint8_t *middle = first + old_count * 4;
        CALL(Vector_CopyDwords, src->first, middle, dst->first);
        CALL_THIS(AT_Vector_CopyDwordsTo, dst, middle, src->last, dst->last);
        uint32_t count = CALL(Vector_Size, src);
        dst->last = dst->first + count * 4;
    }
}

/* sets the style a text starts with. self is the layout's parsing flag, 0x3c4 bytes in */
GAME_FN(0x47bb60, THISCALL, uint32_t, JapaneseText_SetStyle, (uint8_t *self, TextStyle *style)) {
    TextStyle *start = &((TextLayout *)(self - 0x3c4))->start;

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
    start->bold = style->bold;
    start->unknown_59[0] = style->unknown_59[0];
    start->unknown_59[1] = style->unknown_59[1];
    start->unknown_59[2] = style->unknown_59[2];
    start->align = style->align;
    start->word_align = style->word_align;
    start->line_count = style->line_count;
    start->text = style->text;

    uint32_t last = style->unknown_6c;
    start->unknown_6c = last;
    return last;
}
