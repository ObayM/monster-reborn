#include "../types/text_layout.h"

/* copy-assign: copies scalar fields, two vectors (0x28, 0x38), a sub-object at 0x48, and trailing fields */
static uint32_t VecCount_459e20(uint8_t *v) {
    if (FIELD(uint32_t, v, 4) == 0) return 0;
    return (uint32_t)((int32_t)(FIELD(uint32_t, v, 8) - FIELD(uint32_t, v, 4)) >> 2);
}

GAME_FN(0x459e20, THISCALL, uint32_t, TextStyle_Assign, (uint8_t *self, uint8_t *other)) {
    uint8_t *esi, *edi;
    uint32_t a, b, eax;

    TextStyle *to = (TextStyle *)self;
    const TextStyle *from = (const TextStyle *)other;
    to->width = from->width;
    to->line_gap = from->line_gap;
    to->min_line_height = from->min_line_height;
    to->word_gap = from->word_gap;
    *(uint32_t *)to->unknown_14 = *(const uint32_t *)from->unknown_14;
    to->base_size = from->base_size;
    to->font = from->font;
    to->size = from->size;
    to->color = from->color;

    edi = (uint8_t *)&from->unknown_28;
    esi = (uint8_t *)&to->unknown_28;
    if (esi != edi) {
        a = VecCount_459e20(edi);
        b = VecCount_459e20(esi);
        if (a > b) {
            a = CALL(Vector_Size, edi);
            b = CALL(Vector_Capacity, esi);
            if (a > b) {
                CALL_THIS(AT_Vector8_DestroyNothing, esi, FIELD(uint32_t, esi, 4), FIELD(uint32_t, esi, 8));
                CALL(Mem_Free, FIELD(uint32_t, esi, 4));
                int32_t n = (int32_t)CALL(Vector_Size, edi);
                if (n < 0) n = 0;
                eax = CALL(Mem_Alloc, (uint32_t)n << 2);
                FIELD(uint32_t, esi, 4) = eax;
                eax = CALL_THIS(AT_Vector_CopyDwordsTo, esi, FIELD(uint32_t, edi, 4), FIELD(uint32_t, edi, 8), eax);
                FIELD(uint32_t, esi, 8) = eax;
                FIELD(uint32_t, esi, 0xc) = eax;
            } else {
                uint32_t mid = FIELD(uint32_t, edi, 4);
                eax = CALL(Vector_Size, esi);
                mid = mid + eax * 4;
                CALL(Vector_CopyDwords, FIELD(uint32_t, edi, 4), mid, FIELD(uint32_t, esi, 4));
                CALL_THIS(AT_Vector_CopyDwordsTo, esi, mid, FIELD(uint32_t, edi, 8), FIELD(uint32_t, esi, 8));
                eax = CALL(Vector_Size, edi);
                FIELD(uint32_t, esi, 8) = FIELD(uint32_t, esi, 4) + eax * 4;
            }
        } else {
            uint32_t *src = (uint32_t *)FIELD(uint32_t, edi, 4);
            uint32_t *end = (uint32_t *)FIELD(uint32_t, edi, 8);
            uint32_t *dst = (uint32_t *)FIELD(uint32_t, esi, 4);
            while (src != end) {
                *dst = *src;
                src++;
                dst++;
            }
            eax = CALL(Vector_Size, edi);
            FIELD(uint32_t, esi, 8) = FIELD(uint32_t, esi, 4) + eax * 4;
        }
    }

    edi = (uint8_t *)&from->unknown_38;
    esi = (uint8_t *)&to->unknown_38;
    if (esi != edi) {
        a = CALL(Vector_Size, edi);
        b = CALL(Vector_Size, esi);
        if (a > b) {
            a = CALL(Vector_Size, edi);
            b = CALL(Vector_Capacity, esi);
            if (a > b) {
                CALL_THIS(AT_Vector8_DestroyNothing, esi, FIELD(uint32_t, esi, 4), FIELD(uint32_t, esi, 8));
                CALL(Mem_Free, FIELD(uint32_t, esi, 4));
                int32_t n = (int32_t)CALL(Vector_Size, edi);
                if (n < 0) n = 0;
                eax = CALL(Mem_Alloc, (uint32_t)n << 2);
                FIELD(uint32_t, esi, 4) = eax;
                eax = CALL_THIS(AT_Vector_CopyDwordsTo, esi, FIELD(uint32_t, edi, 4), FIELD(uint32_t, edi, 8), eax);
                FIELD(uint32_t, esi, 8) = eax;
                FIELD(uint32_t, esi, 0xc) = eax;
                goto after_vec2;
            }
            uint32_t mid = FIELD(uint32_t, edi, 4);
            eax = CALL(Vector_Size, esi);
            mid = mid + eax * 4;
            CALL(Vector_CopyDwords, FIELD(uint32_t, edi, 4), mid, FIELD(uint32_t, esi, 4));
            CALL_THIS(AT_Vector_CopyDwordsTo, esi, mid, FIELD(uint32_t, edi, 8), FIELD(uint32_t, esi, 8));
        } else {
            eax = CALL(Vector_CopyDwords, FIELD(uint32_t, edi, 4), FIELD(uint32_t, edi, 8), FIELD(uint32_t, esi, 4));
            CALL_THIS(AT_Vector8_DestroyNothing, esi, eax, FIELD(uint32_t, esi, 8));
        }
        eax = CALL(Vector_Size, edi);
        FIELD(uint32_t, esi, 8) = FIELD(uint32_t, esi, 4) + eax * 4;
    }
after_vec2:
    CALL(Vector_AssignDwords, &to->unknown_48, &from->unknown_48);
    to->bold = from->bold;
    to->unknown_59[0] = from->unknown_59[0];
    to->unknown_59[1] = from->unknown_59[1];
    to->unknown_59[2] = from->unknown_59[2];
    to->align = from->align;
    to->word_align = from->word_align;
    to->line_count = from->line_count;
    to->text = from->text;
    to->unknown_6c = from->unknown_6c;
    return (uint32_t)self;
}
