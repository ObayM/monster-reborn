#include "../types/text_layout.h"

/* copies a text style and its three helper vectors into the layout's start style */
GAME_FN(0x4593a0, THISCALL, uint32_t, TextLayout_SetStyle, (TextLayout *self, TextStyle *style)) {
    TextStyle *dst = &self->start;
    Vector *dst_vec = &dst->unknown_28;
    Vector *src_vec = &style->unknown_28;

    dst->width = style->width;
    dst->line_gap = style->line_gap;
    dst->min_line_height = style->min_line_height;
    dst->word_gap = style->word_gap;
    FIELD(uint32_t, dst, 0x14) = FIELD(uint32_t, style, 0x14);
    dst->base_size = style->base_size;
    dst->font = style->font;
    dst->size = style->size;
    dst->color = style->color;

    if (dst_vec != src_vec) {
        uint32_t src_size = src_vec->first == NULL ? 0 : (uint32_t)((int32_t)(src_vec->last - src_vec->first) >> 2);
        uint32_t dst_size = dst_vec->first == NULL ? 0 : (uint32_t)((int32_t)(dst_vec->last - dst_vec->first) >> 2);
        uint32_t n;

        if (src_size > dst_size) {
            n = CALL(Vector_Size, src_vec);
            if (n > CALL(Vector_Capacity, dst_vec)) {
                CALL(Vector8_DestroyNothing, dst_vec->first, dst_vec->last);
                CALL(Mem_Free, dst_vec->first);
                n = CALL(Vector_Size, src_vec);
                if ((int32_t)n < 0) {
                    n = 0;
                }
                dst_vec->first = (uint8_t *)CALL(Mem_Alloc, n << 2);
                uint32_t copy_end = CALL(Vector_CopyDwordsTo, src_vec->first, src_vec->last, dst_vec->first);
                dst_vec->last = (uint8_t *)copy_end;
                dst_vec->end = (uint8_t *)copy_end;
            } else {
                dst_size = CALL(Vector_Size, dst_vec);
                uint8_t *src_mid = src_vec->first + (dst_size << 2);
                CALL(Vector_CopyDwords, src_vec->first, src_mid, dst_vec->first);
                CALL(Vector_CopyDwordsTo, src_mid, src_vec->last, dst_vec->last);
                n = CALL(Vector_Size, src_vec);
                dst_vec->last = dst_vec->first + (n << 2);
            }
        } else {
            uint32_t copy_end = (uint32_t)CALL(Vector_CopyDwords, src_vec->first, src_vec->last, dst_vec->first);
            CALL(Vector8_DestroyNothing, copy_end, dst_vec->last);
            n = CALL(Vector_Size, src_vec);
            dst_vec->last = dst_vec->first + (n << 2);
        }
    }

    CALL(Vector_AssignDwords, &dst->unknown_38, &style->unknown_38);
    CALL(Vector_AssignDwords, &dst->unknown_48, &style->unknown_48);

    dst->bold = style->bold;
    dst->unknown_59[0] = style->unknown_59[0];
    dst->unknown_59[1] = style->unknown_59[1];
    dst->unknown_59[2] = style->unknown_59[2];
    dst->align = style->align;
    dst->word_align = style->word_align;
    dst->line_count = style->line_count;
    dst->text = style->text;
    uint32_t ret = style->unknown_6c;
    dst->unknown_6c = ret;
    return ret;
}
