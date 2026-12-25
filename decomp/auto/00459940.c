#include "../types/text_layout.h"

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
