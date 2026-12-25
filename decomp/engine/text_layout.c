/* Wrapped, tagged text layout */
#include "../types/font.h"
#include "../pictures.h"
#include "../types/text_layout.h"

GAME_EMPTY_INIT(0x4591a0, TextLayout_StaticInit)

/* constructs the text layout: its two styles, the word vectors and the shared references it holds */
GAME_FN(0x4591d0, THISCALL, uint32_t, TextLayout_Construct, (TextLayout *self)) {
    Vector *words = &self->words;
    Vector *extra_a = &FIELD(Vector, self, 0x354);
    Vector *extra_b = &FIELD(Vector, self, 0x364);
    uint8_t alloc_byte;
    uint32_t i;

    self->vtbl = ADDR(TextLayoutRef_BaseVtable);

    CALL(TextStyle_Init, &self->start);
    self->start.vtbl = ADDR(TextStyle_Vtable);
    self->start.word_gap = 0;

    CALL(TextStyle_Init, &self->current);
    self->current.vtbl = ADDR(TextStyle_Vtable);
    self->current.word_gap = 0;

    alloc_byte = ORIG_STACK(uint8_t, 0x0f);
    words->alloc = alloc_byte;
    words->first = 0;
    words->last = 0;
    words->end = 0;

    CALL(Array_ConstructEach, self->unknown_fc, 0x10, 0x10, AT_Vector_ConstructElement, AT_Vector_Free);

    alloc_byte = ORIG_STACK(uint8_t, 0x0f);
    self->unknown_1fc.alloc = alloc_byte;
    self->unknown_1fc.first = 0;
    self->unknown_1fc.last = 0;
    self->unknown_1fc.end = 0;

    extra_a->alloc = alloc_byte;
    extra_a->first = 0;
    extra_a->last = 0;
    extra_a->end = 0;

    extra_b->alloc = alloc_byte;
    extra_b->first = 0;
    extra_b->last = 0;
    extra_b->end = 0;

    self->object.obj = 0;
    self->object.vtbl = ADDR(TextObjectRef_Vtable);
    self->object.prev = 0;
    self->object.next = 0;

    self->strings.obj = 0;
    self->strings.vtbl = ADDR(StringListRef_Vtable);
    self->strings.prev = 0;
    self->strings.next = 0;

    self->picture.obj = 0;
    self->picture.vtbl = ADDR(TextPictureRef_Vtable);
    self->picture.prev = 0;
    self->picture.next = 0;

    self->vtbl = ADDR(TextLayout_Vtable);
    self->unknown_20c[0] = 0;
    self->unknown_20c[0x100] = 1;
    self->pending_char = 0;
    self->pending_result = 0;
    self->override_style = 0;
    self->override_color = 0x00808080;
    self->override_384 = 0xffffffff;
    self->pushed_text = 0;

    for (i = 0; i < 0x10; ++i) {
        FIELD(uint32_t, self, 0x314 + i * 4) = 0;
    }

    self->vertical = 0;
    self->parsing = 0;

    return (uint32_t)self;
}

/* scalar deleting destructor: runs the base destructor, then frees the object if flag bit 0 is set */
GAME_FN(0x459380, THISCALL, uint32_t, TextStyle_Delete, (TextStyle *self, uint32_t flags)) {
    CALL_THIS(0x47b8c0, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}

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

GAME_FN(0x459550, THISCALL, uint32_t, TextLayout_GetWords, (TextLayout *self)) {
    return (uint32_t)(uintptr_t)&self->words;
}

/* does nothing */
GAME_FN(0x459560, THISCALL, void, TextLayout_NoOp, (TextLayout *self, uint32_t a, uint32_t b, uint32_t c)) {}

/* forwards the implicit this pointer and three stack arguments to TextLayout_SetUpFont */
GAME_FN(0x459570, THISCALL, uint32_t, TextLayout_ForwardSetupFont, (TextLayout *self, uint8_t *obj, uint8_t *style, const char *text)) {
    return CALL(TextLayout_SetUpFont, self, obj, style, text);
}

/* true while the layout is not in the middle of parsing */
GAME_FN(0x459590, THISCALL, uint32_t, TextLayout_IsNotParsing, (TextLayout *self)) {
    return self->parsing == 0;
}

/* 1 if the current style still has text left to lay out */
GAME_FN(0x4595a0, THISCALL, uint32_t, TextLayout_HasMoreText, (TextLayout *self)) {
    const char *text = self->current.text;
    if (text != NULL && *text != '\0') {
        return 1;
    }
    return 0;
}

/* Makes the style reached while laying out the starting style. */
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

GAME_DELETE(0x459790, TextLayout_Delete, TextLayout_Destruct)

/* destructor: lets go of the shared picture, string list and text object, frees the word array and clears the styles */
GAME_FN(0x4597d0, THISCALL, void, TextLayout_Destruct, (TextLayout *layout)) {
    layout->vtbl = ADDR(TextLayout_Vtable);

    layout->picture.vtbl = ADDR(TextPictureRef_Vtable);
    CALL(SharedRef_ResetImage, &layout->picture);
    layout->picture.vtbl = ADDR(BaseRef_Vtable);

    layout->strings.vtbl = ADDR(StringListRef_Vtable);
    CALL(SharedRef_ReleaseStringList, &layout->strings);
    layout->strings.vtbl = ADDR(BaseRef_Vtable);

    layout->object.vtbl = ADDR(TextObjectRef_Vtable);
    CALL(SharedRef_Release, &layout->object);
    layout->object.vtbl = ADDR(BaseRef_Vtable);

    CALL(String_Tidy, &FIELD(String, layout, 0x364), 1);

    Vector *extra = &FIELD(Vector, layout, 0x354);
    CALL(Mem_Free, extra->first);
    extra->first = NULL;
    extra->last = NULL;
    extra->end = NULL;

    CALL(Mem_Free, layout->unknown_1fc.first);
    layout->unknown_1fc.first = NULL;
    layout->unknown_1fc.last = NULL;
    layout->unknown_1fc.end = NULL;

    CALL(Array_DestructEach, layout->unknown_fc, 0x10, 0x10, AT_Vector_Free);

    Vector *words = &layout->words;
    CALL_THIS(AT_Vector_FreeOwnedRange, words, words->first, words->last);
    CALL(Mem_Free, words->first);
    words->first = NULL;
    words->last = NULL;
    words->end = NULL;

    CALL(TextStyle_Destroy, &layout->current);
    CALL(TextStyle_Destroy, &layout->start);

    layout->vtbl = ADDR(TextLayoutRef_BaseVtable);
}

/* the rect of the word at idx: the words vector keeps an OwnedPtr per word, its ptr is four int32s */
static int32_t *Word_Rect(TextLayout *self, int32_t idx) {
    return FIELD(int32_t *, self->words.first, idx * 8 + 4);
}

/* the two side lists kept per word, built like std::vector; the allocator byte is stored as a whole dword */
typedef struct WordVector {
    uint32_t alloc;
    uint32_t first;
    uint32_t last;
    uint32_t end;
} WordVector;

/* lays out the items of a wrapped/aligned row container (rows of rects, per-item alignment) */
GAME_FN(0x459940, THISCALL, void, TextLayout_ArrangeRows, (TextLayout *self)) {
    WordVector row_aligns;      /* per word: how it sits in the row (0 top, 1 middle, 2 bottom) */
    WordVector row_flags;       /* per word: a flag byte copied from self->unknown_04[0] */
    int32_t rect[4];
    int32_t line_width, top, row_height, word_index, row_indent, max_bottom, text_align, run, delta;

    CALL(TextStyle_Assign, &self->current, &self->start);
    row_height = 0;
    CALL(Vector_EraseTail32, &self->unknown_1fc, self->unknown_1fc.first, self->unknown_1fc.last);
    line_width = 0;
    FIELD(uint32_t, self, 0x310) = 0;
    CALL(Vector_EraseOwned, &self->words, self->words.first, self->words.last);
    CALL(Vector_EraseTail32, &FIELD(Vector, self, 0x354),
         (uint32_t *)FIELD(uint32_t, self, 0x358), (uint32_t *)FIELD(uint32_t, self, 0x35c));

    row_flags.alloc = 0;
    row_flags.first = 0;
    row_flags.last = 0;
    row_flags.end = 0;
    row_aligns.alloc = 0;
    row_aligns.first = 0;
    row_aligns.last = 0;
    row_aligns.end = 0;
    top = 0;
    word_index = 0;
    max_bottom = 0;
    row_indent = 0;

next_run:
    text_align = self->current.align;
    run = (int32_t)CALL(TextLayout_NextRun, self, rect);

recheck:
    /* a row is full when the next word would stick out past the line and may not hang */
    if ((line_width != 0 && rect[2] + line_width + row_indent > self->current.width &&
         (uint8_t)CALL_THIS(AT_TextLayout_IsHangingChar, self, FIELD(uint32_t, self, 0x37c)) == 0) ||
        run == 1 || run == 2) {
        delta = 0;
        if (text_align == 0) {
            delta = row_indent;
        } else if (text_align == 1) {
            delta = (self->current.width - line_width) >> 1;
        } else if (text_align == 2) {
            delta = self->current.width - line_width;
        }
        for (;;) {
            uint8_t *first = self->words.first;
            int32_t count;
            int32_t *word;
            int32_t word_width;
            int32_t word_align;
            if (first == 0) break;
            count = (int32_t)(self->words.last - first) >> 3;
            if ((uint32_t)word_index >= (uint32_t)count) break;
            word = Word_Rect(self, word_index);
            word_width = word[2];
            word[0] = word[0] + delta;
            word = Word_Rect(self, word_index);
            word[2] = word[2] + delta;
            word = Word_Rect(self, word_index);
            if (word[2] > max_bottom) max_bottom = word[2];
            delta = self->current.word_gap + word_width + delta - 4;
            word_align = ((int32_t *)(uintptr_t)row_aligns.first)[word_index];
            if (word_align == 0) {
                int32_t shift = row_height - word[3] + top;
                word[1] = word[1] + shift;
                Word_Rect(self, word_index)[3] = row_height + top;
            } else if (word_align == 1) {
                int32_t shift = (row_height - word[3]) / 2;
                word[1] = word[1] + (shift + top);
                Word_Rect(self, word_index)[3] = (row_height - shift) + top;
            } else if (word_align == 2) {
                word[1] = word[1] + top;
                Word_Rect(self, word_index)[3] += top;
            }
            word = Word_Rect(self, word_index);
            word[2] = word[2] - 4;
            if (((uint8_t *)(uintptr_t)row_flags.first)[word_index] != 0) {
                Word_Rect(self, word_index)[2] += 2;
            }
            word_index++;
        }
        if (self->words.first == 0) {
            word_index = 0;
        } else {
            word_index = (int32_t)(self->words.last - self->words.first) >> 3;
        }
        if (row_height != 0) {
            top += self->current.line_gap + row_height;
        } else if (run != 2) {
            top += self->current.min_line_height;
        }
        line_width = 0;
        row_height = 0;
        int32_t hang = FIELD(int32_t, self, 0x310);
        if (hang != 0) {
            FIELD(uint32_t, self, 0x310) = 0;
            row_indent = (self->current.word_gap + rect[2] - 4) * hang;
        }
    }
    if (run == 1) goto next_run;
    if (run == 2) goto finish;

    line_width = self->current.word_gap + rect[2] - 4 + line_width;
    if (self->unknown_04[0] == 0) {
        if (row_height < rect[3]) row_height = rect[3];
    } else {
        if (row_height < rect[3] + 2) row_height = rect[3] + 2;
    }
    if (row_height < self->current.min_line_height) row_height = self->current.min_line_height;

    int32_t *item = (int32_t *)CALL(Mem_Alloc, 0x10);
    uint32_t owns = (item != 0) ? 1 : 0;
    item[0] = rect[0];
    item[1] = rect[1];
    item[2] = rect[2];
    item[3] = rect[3];
    CALL(Vector_PushOwned, &self->words, (((uint32_t)(uintptr_t)item) & 0xffffff00) | owns, item);
    CALL(Vector_InsertBytes, &row_flags, row_flags.last, 1, &self->unknown_04[0]);
    CALL(Vector_InsertN32, &row_aligns, (uint32_t *)row_aligns.last, 1, &self->current.word_align);
    /* a negative run code is negated and the row break checked again with the same rect */
    if (run < 0) {
        run = -run;
        goto recheck;
    }
    goto next_run;

finish:
    if (top != 0 && max_bottom != 0) {
        VCALL(self, 0x34, max_bottom, top);
        CALL(TextStyle_Assign, &self->current, &self->start);
        self->unknown_1fc.last = self->unknown_1fc.first;
        self->current_slot = (uint32_t)(uintptr_t)self->words.first;
        self->parsing = 1;
        CALL(Mem_Free, row_aligns.first);
        CALL(Mem_Free, row_flags.first);
    } else {
        uint8_t *first = self->words.first;
        uint8_t *last = self->words.last;
        uint8_t *slot;
        for (slot = first; slot != last; slot += 8) {
            CALL(ThreadTable_FreeSlot, slot);
        }
        self->words.last = first;
        VCALL(self, 0x34, 1, 1);
        CALL(Mem_Free, row_aligns.first);
        CALL(Mem_Free, row_flags.first);
    }
}

/* copy-assign: copies scalar fields, two vectors (0x28, 0x38), a sub-object at 0x48, and trailing fields */
static uint32_t VecCount(uint8_t *v) {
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
        a = VecCount(edi);
        b = VecCount(esi);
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

enum { TEXTLAYOUT_ADD_WORD = 0x2c };

/* laid out like the original's frame: a string length that runs past ch reads on into word */
typedef struct WordFrame {
    uint8_t pad[3];
    uint8_t in_word;
    uint32_t ch;                /* one character, as NextToken hands it over */
    String word;
} WordFrame;

static uint32_t StrLen(const uint8_t *s) {
    const uint8_t *p = s;
    while (*p != 0) {
        p++;
    }
    return (uint32_t)(p - s);
}

static void CopyBytes(uint8_t *dst, const uint8_t *src, uint32_t n) {
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}

/* lets go of a string's buffer: the byte in front of the text counts the other users */
static void Buffer_Release(uint8_t *text) {
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
}

/* Splits text into words and queues each one. */
GAME_FN(0x45a0b0, THISCALL, void, TextLayout_AddText, (TextLayout *self, uint32_t count))
{
    WordFrame f;

    if (self->parsing == 0)
        return;
    if (count == 0)
        return;

    for (;;) {
        f.word.alloc = (uint8_t)count;
        f.word.text = NULL;
        uint32_t blank_length = StrLen((const uint8_t *)ADDR(String_Blank));
        f.word.length = 0;
        f.word.room = 0;
        CALL(String_AssignN, &f.word, ADDR(String_Blank), blank_length);

        f.ch = 0;
        f.in_word = 0;
        uint32_t token = CALL(TextLayout_NextToken, self, &f.ch);

        if (token == 2) {
            self->parsing = 0;
            Buffer_Release((uint8_t *)f.word.text);
            return;
        }
        if (token != 1) {
            /* gathers characters up to the end of the word or the next tag */
            do {
                uint32_t added = StrLen((const uint8_t *)&f.ch);
                uint32_t npos = String_NoPosition;

                if (npos - f.word.length <= added)
                    CALL(String_ThrowLengthError);

                if (added != 0) {
                    uint32_t new_length = f.word.length + added;
                    if ((uint8_t)CALL(String_Reserve, &f.word, new_length, 0) != 0) {
                        CopyBytes((uint8_t *)f.word.text + f.word.length, (const uint8_t *)&f.ch, added);
                        f.word.length = new_length;
                        f.word.text[new_length] = 0;
                    }
                }

                if (f.ch == ' ' || f.ch == '-') {
                    if (f.in_word != 0)
                        break;
                } else {
                    f.in_word = 1;
                    if (*self->current.text == '<')
                        break;
                }
            } while (CALL(TextLayout_NextToken, self, &f.ch) == 0);

            VCALL(self, TEXTLAYOUT_ADD_WORD, &self->current, &f.word, FIELD(uint32_t, self->current_slot, 4));

            count--;
            uint8_t *text = (uint8_t *)f.word.text;
            self->current_slot += 8;
            Buffer_Release(text);
        } else {
            Buffer_Release((uint8_t *)f.word.text);
        }

        String_Reset(&f.word);
        if (count == 0)
            return;
    }
}

/* A character that may stick out past the line end. */
GAME_FN(0x45a2e0, STDCALL, uint32_t, TextLayout_IsHangingChar, (uint32_t ch)) {
    const uint8_t *p = TextLayout_HangingChars;
    if (*p == 0) {
        return (uint32_t)(uintptr_t)p & 0xffffff00;
    }
    do {
        uint32_t c = *p++;
        if (c == ch) {
            return ((uint32_t)(uintptr_t)p & 0xffffff00) | 1;
        }
    } while (*p != 0);
    return (uint32_t)(uintptr_t)p & 0xffffff00;
}

typedef struct RunString {
    uint32_t alloc; /* 0x00 */
    char *text;     /* 0x04 */
    uint32_t length;/* 0x08 */
    uint32_t room;  /* 0x0c */
} RunString;
_Static_assert(offsetof(RunString, text) == 4 && offsetof(RunString, length) == 8, "RunString");

/* measures wrapped text into a rect, returns status (negated result of the char reader on success) */
GAME_FN(0x45a310, THISCALL, int32_t, TextLayout_NextRun, (uint8_t *self, uint32_t *rect)) {
    RunString run;
    int32_t token[4];
    uint32_t font_data[19];
    uint8_t had_word;
    uint32_t length, index, status, text_address;
    int32_t font_size;
    uint8_t *style;
    int32_t measured_width;

    FIELD(uint8_t, self, 4) = 0;
    FIELD(uint32_t, self, 0x37c) = 0;
    *(uint8_t *)&run = (uint8_t)(uint32_t)rect;
    CALL(String_Tidy, &run, 0);

    length = 0;
    while (((const char *)ADDR(String_Blank))[length] != 0) length++;
    if ((uint8_t)CALL(String_Reserve, &run, length, 1)) {
        for (index = 0; index < length; index++) run.text[index] = ((const char *)ADDR(String_Blank))[index];
        run.length = length;
        run.text[length] = 0;
    }
    had_word = 0;
    status = CALL(TextLayout_NextToken, self, token);
    token[3] = (int32_t)status;
    if (status != 0) {
        CALL(String_Tidy, &run, 1);
        return (int32_t)status;
    }
    for (;;) {
        uint32_t limit = String_NoPosition;
        length = 0;
        while (((char *)token)[length] != 0) length++;
        if (!(limit - run.length > length)) CALL(String_ThrowLengthError);
        if (length != 0) {
            uint32_t new_length = run.length + length;
            if ((uint8_t)CALL(String_Reserve, &run, new_length, 0)) {
                char *out = run.text + run.length;
                for (index = 0; index < length; index++) out[index] = ((char *)token)[index];
                CALL(String_SetLength, &run, new_length);
            }
        }
        if (token[0] == 0x20 || token[0] == 0x2d) {
            if (had_word) goto check_break;
        } else {
            had_word = 1;
        check_break:
            if (token[0] == 0x20 || token[0] == 0x2d || **(char **)(self + 0xe4) == 0x3c) break;
        }
        status = CALL(TextLayout_NextToken, self, token);
        token[3] = (int32_t)status;
        if (status != 0) break;
    }

    style = self + 0x7c;
    CALL(Font_Construct, font_data);
    text_address = run.text ? (uint32_t)run.text : ADDR(String_Empty);
    CALL(TextLayout_SetUpFont, self, font_data, style, text_address);
    font_size = FIELD(int32_t, style, 0x20);
    CALL(Font_SetHeight, font_data, font_size);
    status = CALL(Font_Measure, font_data, &token[1], &token[2]);
    while (status == 0) {
        measured_width = token[1];
        font_size--;
        if (font_size == 1 || measured_width < FIELD(int32_t, style, 4)) {
            char *first;
            WIN32(SetRect, rect, 0, 0, measured_width, token[2]);
            if (run.length == 1) {
                first = run.text;
                if (first) {
                    uint8_t users = (uint8_t)first[-1];
                    if (users != 0 && users != 0xff) {
                        CALL(String_Reserve, &run, 1, 0);
                        first = run.text;
                    }
                    if (first) {
                        first[-1] = (char)0xff;
                        first = run.text;
                    }
                } else {
                    first = (char *)ADDR(String_Empty);
                }
                FIELD(int32_t, self, 0x37c) = (int32_t)*first;
            }
            font_size = -token[3];
            CALL(Font_Destruct, font_data);
            first = run.text;
            if (first) {
                uint8_t users = (uint8_t)first[-1];
                if (users != 0 && users != 0xff) {
                    first[-1] = (char)(users - 1);
                } else {
                    CALL(Mem_Free, first - 1);
                }
            }
            return font_size;
        }
        CALL(Font_SetHeight, font_data, font_size);
        status = CALL(Font_Measure, font_data, &token[1], &token[2]);
    }
    CALL(Font_Destruct, font_data);
    if (run.text) {
        char *first = run.text;
        uint8_t users = (uint8_t)first[-1];
        if (users != 0 && users != 0xff) {
            first[-1] = (char)(users - 1);
            return 3;
        }
        CALL(Mem_Free, first - 1);
    }
    return 3;
}

/* whether the text where reading has got to starts with the tag, which is then skipped */
#define MATCH(tag) ((uint8_t)CALL_THIS(AT_TextLayout_MatchTag, self, &self->current.text, tag))

/* HTML-ish markup tokenizer: fetches next char/token and handles <BR>, <P>, <B>, <FONT>, </FONT> */
GAME_FN(0x45a610, THISCALL, uint32_t, TextLayout_NextToken, (TextLayout *self, uint32_t *out))
{
    TextStyle *style = &self->current;
    uint32_t size_change = 0;

    if (self->pending_char) {
        *out = self->pending_char;
        uint32_t result = self->pending_result;
        self->pending_char = 0;
        return result;
    }
    if (self->pushed_text) {
        *out = (uint8_t)*self->pushed_text;
        if (*++self->pushed_text == 0)
            self->pushed_text = NULL;
        return 0;
    }

    for (;;) {
        uint8_t c = *style->text;
        if (c == 0)
            return 2;

        if (c == '<') {
            if (MATCH(STR(0x5eb5d8, "<BR>")))
                return 1;
            if (MATCH(STR(0x5ebe94, "</P>"))) {
                style->align = 0;
                return 1;
            }
            if (MATCH(STR(0x5ebe8c, "<HR>")))
                return 2;
            if (MATCH(STR(0x5ebe88, "<B>"))) {
                style->bold = 1;
                continue;
            }
            if (MATCH(STR(0x5ebe80, "</B>"))) {
                style->bold = 0;
                continue;
            }

            if (MATCH(STR(0x5ebe78, "<FONT"))) {
                /* the three vectors keep the font, size and color to go back to */
                CALL(Vector_InsertN32, &style->unknown_28, style->unknown_28.last, 1, &style->font);
                CALL(Vector_InsertN32, &style->unknown_38, style->unknown_38.last, 1, &style->size);
                CALL(Vector_InsertN32, &style->unknown_48, style->unknown_48.last, 1, &style->color);

                for (;;) {
                    if (CALL_THIS(AT_Text_AtEnd, self, &style->text))
                        return 3;

                    if (MATCH(STR(0x5ebe70, "size="))) {
                        if (CALL_THIS(AT_TextLayout_ParseQuotedInt, self, &style->text, &size_change))
                            return 3;
                        int32_t base = style->base_size;
                        int32_t size;
                        switch ((int32_t)size_change) {
                        case 0:  size = base; break;
                        case 1:  size = base * 3 / 2; break;
                        case 2:  size = base * 2; break;
                        case 3:  size = base * 3; break;
                        case 4:  size = base * 4; break;
                        case -4: size = base / 4; break;
                        case -3: size = base / 3; break;
                        case -2: size = base / 2; break;
                        case -1: size = base * 2 / 3; break;
                        default: size = base * size_change; break;
                        }
                        style->size = size;
                        continue;
                    }
                    if (MATCH(STR(0x5ebe68, "color="))) {
                        if (CALL_THIS(AT_TextLayout_ParseQuotedColor, self, &style->text, &style->color))
                            return 3;
                        continue;
                    }
                    if (MATCH(ADDR(TextLayout_TagEndChar)))
                        break;
                }
                continue;
            }

            if (MATCH(STR(0x5ebe5c, "</FONT>"))) {
                Vector *fonts = &style->unknown_28;
                if (fonts->first && ((uint32_t)(fonts->last - fonts->first) & ~3u)) {
                    style->font = ((int32_t *)fonts->last)[-1];
                    fonts->last -= 4;
                    style->size = ((int32_t *)style->unknown_38.last)[-1];
                    style->unknown_38.last -= 4;
                    style->color = ((uint32_t *)style->unknown_48.last)[-1];
                    style->unknown_48.last -= 4;
                }
                continue;
            }
        }

        *out = (uint8_t)*style->text;
        style->text++;
        uint32_t character = *out;
        if (character == 10)
            continue;
        if (character != 13)
            return 0;
        style->line_count++;
    }
}

/* forwards to the tag matcher */
GAME_FN(0x45aa50, STDCALL, uint32_t, TextLayout_MatchTag, (char **text, const char *tag)) {
    return CALL(Parse_Match, text, tag);
}

/* forwards to the quoted-number parser */
GAME_FN(0x45aa70, STDCALL, uint32_t, TextLayout_ParseQuotedInt, (uint8_t **cursor, int32_t *value)) {
    return CALL(Parse_QuotedInt, cursor, value);
}

/* forwards to the quoted-color parser */
GAME_FN(0x45aa90, STDCALL, uint32_t, TextLayout_ParseQuotedColor, (char **text, uint32_t *out)) {
    return CALL(Parse_QuotedColor, text, out);
}

/* builds the font for a piece of text from the style, using the layout's override colors when they are set */
GAME_FN(0x45aab0, THISCALL, uint32_t, TextLayout_SetUpFont,
        (TextLayout *self, Font *font, TextStyle *style, const char *str)) {
    String text;
    uint32_t length = 0;
    const char *scan = str;
    while (*scan++) length++;
    text.alloc = (uint8_t)(uint32_t)str;
    text.text = NULL;
    text.length = 0;
    text.room = 0;
    if ((uint8_t)CALL(String_Reserve, &text, length, 1)) {
        char *dest = text.text;
        uint32_t i;
        for (i = 0; i < length; i++) dest[i] = str[i];
        text.text[length] = 0;
        text.length = length;
    }
    CALL(String_Assign, font, &text);
    if (text.text) {
        uint8_t *users = (uint8_t *)text.text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    text.text = NULL;
    text.length = 0;
    text.room = 0;

    CALL(Font_SetWeight, font, (style->bold == 0) ? 400 : 700);
    CALL(Font_SetHeight, font, style->size);
    CALL(Font_SetFaceByIndex, font, style->font);
    if (self->override_style == 0) {
        CALL(Font_SetColor, font, style->color);
        CALL(Font_SetShadowColor, font, FIELD(uint32_t, style, 0x14));
    } else {
        CALL(Font_SetColor, font, self->override_color);
        CALL(Font_SetShadowColor, font, self->override_384);
    }
    CALL(Font_SetItalic, font, FIELD(uint8_t, style, 0x59));
    CALL(Font_SetUnderline, font, FIELD(uint8_t, style, 0x5a));
    CALL(Font_SetStrikeout, font, FIELD(uint8_t, style, 0x5b));
    return CALL(Font_SetQuality, font, 4);
}
