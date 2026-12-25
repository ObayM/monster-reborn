#include "../types/text_layout.h"

/* Copies the style in effect while laying out over the starting style. */
GAME_FN(0x4595c0, THISCALL, uint32_t, TextLayout_KeepCurrentStyle, (TextLayout *self)) {
    TextStyle *start = &self->start;
    TextStyle *current = &self->current;

    start->width = current->width;
    start->line_gap = current->line_gap;
    start->min_line_height = current->min_line_height;
    start->word_gap = current->word_gap;
    *(uint32_t *)start->unknown_14 = *(uint32_t *)current->unknown_14;
    start->base_size = current->base_size;
    start->font = current->font;
    start->size = current->size;
    start->color = current->color;

    Vector *dst = &start->unknown_28;
    Vector *src = &current->unknown_28;

    if (dst != src) {
        uint32_t *src_first = (uint32_t *)src->first;
        uint32_t src_count;
        if (src_first != NULL) {
            src_count = (uint32_t)((int32_t)(src->last - (uint8_t *)src_first) >> 2);
        } else {
            src_count = 0;
        }

        uint32_t *dst_first = (uint32_t *)dst->first;
        uint32_t dst_count;
        if (dst_first != NULL) {
            dst_count = (uint32_t)((int32_t)(dst->last - (uint8_t *)dst_first) >> 2);
        } else {
            dst_count = 0;
        }

        if (src_count <= dst_count) {
            uint32_t *new_last = (uint32_t *)CALL(Vector_CopyDwords, src_first, (uint32_t *)src->last, dst_first);
            CALL(Vector8_DestroyNothing, new_last, dst->last);
            uint32_t src_size = CALL(Vector_Size, src);
            dst->last = dst->first + src_size * 4;
        } else {
            uint32_t needed = CALL(Vector_Size, src);
            uint32_t capacity = CALL(Vector_Capacity, dst);

            if (needed <= capacity) {
                uint32_t *src_first = (uint32_t *)src->first;
                uint32_t dst_size = CALL(Vector_Size, dst);
                uint32_t *copy_dst = (uint32_t *)dst->first;
                uint32_t *copy_src = (uint32_t *)src->first;
                uint32_t *midpoint = src_first + dst_size;

                CALL(Vector_CopyDwords, copy_src, midpoint, copy_dst);

                uint32_t *old_last = (uint32_t *)dst->last;
                uint32_t *src_last = (uint32_t *)src->last;
                CALL(Vector_CopyDwordsTo, midpoint, src_last, old_last);

                uint32_t src_size = CALL(Vector_Size, src);
                dst->last = dst->first + src_size * 4;
            } else {
                uint32_t *old_last = (uint32_t *)dst->last;
                uint32_t *old_first = (uint32_t *)dst->first;
                CALL(Vector8_DestroyNothing, old_first, old_last);
                CALL(Mem_Free, dst->first);

                int32_t count = (int32_t)CALL(Vector_Size, src);
                if (count < 0) {
                    count = 0;
                }
                uint32_t alloc = CALL(Mem_Alloc, count * 4);
                dst->first = (uint8_t *)alloc;

                uint32_t *src_last = (uint32_t *)src->last;
                uint32_t *src_first = (uint32_t *)src->first;
                uint32_t new_end = CALL(Vector_CopyDwordsTo, src_first, src_last, alloc);
                dst->last = (uint8_t *)new_end;
                dst->end = (uint8_t *)new_end;
            }
        }
    }

    CALL(Vector_AssignDwords, &start->unknown_38, &current->unknown_38);
    CALL(Vector_AssignDwords, &start->unknown_48, &current->unknown_48);

    start->bold = current->bold;
    start->unknown_59[0] = current->unknown_59[0];
    start->unknown_59[1] = current->unknown_59[1];
    start->unknown_59[2] = current->unknown_59[2];
    start->align = current->align;
    start->word_align = current->word_align;
    start->line_count = current->line_count;
    start->text = current->text;
    uint32_t result = current->unknown_6c;
    start->unknown_6c = result;
    return result;
}
