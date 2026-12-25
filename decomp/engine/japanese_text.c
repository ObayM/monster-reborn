/* Japanese text layout */
#include "../types/text_layout.h"

/* allocates a TextStyle and makes the caller-supplied holder its only shared user */
GAME_FN(0x47b840, STDCALL, uint32_t, JapaneseTextFactory_CreateStyle, (SharedRef *holder)) {
    TextStyle *style = (TextStyle *)CALL(Mem_Alloc, sizeof(TextStyle));
    if (style) {
        CALL(TextStyle_Init, style);
        style->vtbl = (ADDR(JapaneseTextFactory_Vtable) + 0x8);
        style->word_gap = 0;
        style->font = 2;
    }
    holder->obj = style;
    holder->vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    holder->prev = holder;
    holder->next = holder;
    return (uint32_t)holder;
}

/* the Japanese text box: 0x454 bytes, the surface at the end fills it out exactly */
typedef struct JapaneseTextBox {
    uint32_t vtbl;              /* 0x00 */
    uint8_t unknown_04[0x3c0];  /* 0x04 */
    uint32_t layout_vtbl;       /* 0x3c4 */
    uint32_t unknown_3c8;       /* 0x3c8 */
    uint8_t unknown_3cc[4];     /* 0x3cc */
    uint8_t unknown_3d0;        /* 0x3d0 */
    uint8_t unknown_3d1[3];     /* 0x3d1 */
    Surface surface;            /* 0x3d4 */
} JapaneseTextBox;
_Static_assert(sizeof(JapaneseTextBox) == 0x454, "JapaneseTextBox");
_Static_assert(offsetof(JapaneseTextBox, layout_vtbl) == 0x3c4, "JapaneseTextBox.layout_vtbl");
_Static_assert(offsetof(JapaneseTextBox, surface) == 0x3d4, "JapaneseTextBox.surface");

/* allocates and initializes an inner game object, then fills the small wrapper structure */
GAME_FN(0x47b8d0, STDCALL, uint32_t, JapaneseTextFactory_CreateBox, (SharedRef *out)) {
    JapaneseTextBox *box = (JapaneseTextBox *)CALL(Mem_Alloc, 0x454);
    uint32_t *layout_vtbl = NULL;

    if (box) {
        CALL(Text_Init, box);

        layout_vtbl = &box->layout_vtbl;
        *layout_vtbl = ADDR(TextLayoutRef_BaseVtable);
        box->unknown_3c8 = 0;
        box->unknown_3d0 = 0;
        box->vtbl = ADDR(JapaneseTextBox_Vtable);
        *layout_vtbl = ADDR(JapaneseTextFactory_Vtable) + 0x4c;

        /* the hanging characters, a std::string passed by value */
        uint32_t chars[4];
        chars[0] = (ORIG_STACK(uint32_t, -0x10) & 0xffffff00u) | (uint32_t)(uint8_t)(uint32_t)out;
        chars[1] = 0;
        chars[2] = 0;
        chars[3] = 0;

        const uint8_t *literal = (const uint8_t *)ADDR(JapaneseTextFactory_Punctuation);
        uint32_t len = 0;
        while (literal[len] != 0) {
            ++len;
        }

        if (CALL(String_Reserve, (String *)chars, len, 1) & 0xffu) {
            uint8_t *text = (uint8_t *)chars[1];
            for (uint32_t i = 0; i < len; ++i) {
                text[i] = literal[i];
            }
            CALL(String_SetLength, (String *)chars, len);
        }

        CALL(JapaneseText_SetHangingChars, box, chars[0], chars[1], chars[2], chars[3]);
        CALL(Surface_Construct, &box->surface);
        box->vtbl = ADDR(JapaneseTextFactory_Vtable) + 0x34;
        *layout_vtbl = ADDR(JapaneseTextFactory_Vtable) + 0xc;
    }

    out->obj = layout_vtbl;
    out->vtbl = ADDR(SharedRef_TextLayoutVtable);
    out->prev = out;
    out->next = out;
    return (uint32_t)out;
}

/* memcpy as the original does it, four bytes at a time and then the rest */
static void Text_Copy(uint8_t *to, uint8_t *from, uint32_t length) {
    for (uint32_t n = length >> 2; n != 0; n--) {
        uint32_t word = *(uint32_t *)from;
        *(uint32_t *)to = word;
        from += 4;
        to += 4;
    }
    for (uint32_t n = length & 3; n != 0; n--) {
        uint8_t byte = *from;
        *to = byte;
        from++;
        to++;
    }
}

/* String::assign with the string passed by value: (alloc, text, length, room), let go of at the end */
GAME_FN(0x47ba00, THISCALL, void, JapaneseText_SetHangingChars,
        (uint8_t *self, uint32_t alloc, char *text, uint32_t length, uint32_t room)) {
    uint32_t limit = String_NoPosition;
    uint32_t count = limit < length ? limit : length;
    String *chars = (String *)(self + 0x364);

    if (chars == (String *)STACK_ARGS(uint32_t, 0)) {
        /* assigning to itself: erase what is after count, then nothing before it */
        if (chars->length < count)
            CALL(String_ThrowOutOfRange);
        CALL(Str_Unshare, chars);
        uint32_t rest = chars->length - count;
        uint32_t cut = limit;
        if (rest < cut)
            cut = rest;
        if (cut != 0) {
            char *at = chars->text + count;
            CALL(Mem_MoveBytes, at, at + cut, rest - cut);
            uint32_t shorter = chars->length - cut;
            if ((uint8_t)CALL(String_Reserve, chars, shorter, 0))
                CALL(String_SetLength, chars, shorter);
        }
        CALL(String_Erase, chars, 0, 0);
    } else if (count != 0 && count == length
               && (uint8_t)(text ? text : (char *)ADDR(String_Empty))[-1] < 0xfe) {
        /* share the text */
        CALL(String_Tidy, chars, 1);
        char *shared = text ? text : (char *)ADDR(String_Empty);
        chars->text = shared;
        chars->length = length;
        chars->room = room;
        shared[-1]++;
    } else if ((uint8_t)CALL(String_Reserve, chars, count, 1)) {
        uint8_t *from = text ? (uint8_t *)text : (uint8_t *)ADDR(String_Empty);
        Text_Copy((uint8_t *)chars->text, from, count);
        CALL(String_SetLength, chars, count);
    }

    if (text) {
        uint8_t users = (uint8_t)text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = users - 1;
    }
}

/* keeps the first argument at 0x3c8 */
GAME_FN(0x47bb50, THISCALL, uint32_t, JapaneseText_SetValue3c8,
        (uint8_t *self, uint32_t value, uint32_t unused2, uint32_t unused3))
{
    return FIELD(uint32_t, self, 0x3c8) = value;
}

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

/* forwards to Text_ApplyStyle with `this` shifted by -0x3c4 and three arguments */
GAME_FN(0x47bd50, THISCALL, uint32_t, JapaneseText_SetUpFont, (uint8_t *self, uint32_t target, uint32_t source, uint32_t text)) {
    return CALL(Text_ApplyStyle, self - 0x3c4, target, source, text);
}

/* resumes parsing at the style's current position, then resets the word cursor to the words list */
GAME_FN(0x47bd70, THISCALL, uint32_t, JapaneseText_ArrangeRows, (uint8_t *self)) {
    TextLayout *layout = (TextLayout *)(self - 0x3c4);
    uint32_t position = CALL(TextStyle_GetPosition, &layout->start);
    CALL(Text_Set, layout, 1);
    CALL(Text_SkipTo, layout, position);
    uint32_t words_start = (uint32_t)(uintptr_t)layout->words.first;
    FIELD(uint32_t, self, 8) = words_start;
    FIELD(uint8_t, self, 0xc) = 1;
    return words_start;
}

/* reads up to tokens * 4 items from the stream and hands each to the layout's handler; the first error stops parsing */
GAME_FN(0x47bdb0, THISCALL, void, JapaneseText_AddText, (uint8_t *self, uint32_t tokens)) {
    TextLayout *layout = (TextLayout *)(self - 0x3c4);
    uint32_t count = tokens * 4;
    if (FIELD(uint8_t, self, 0xc) == 0) return;
    /* the parameter's slot is reused for each token that TextParser_NextToken writes */
    while (count != 0) {
        uint32_t result = CALL(TextParser_NextToken, layout, &tokens);
        if (result == 1) continue;
        if (result != 0) {
            FIELD(uint8_t, self, 0xc) = 0;
            return;
        }
        VCALL(layout, 0x14, layout->current_slot, tokens, FIELD(uint32_t *, self, 8)[1]);
        FIELD(uint32_t, self, 8) += 8;
        count--;
    }
}

GAME_FN(0x47be20, THISCALL, uint32_t, JapaneseText_IsNotParsing, (uint8_t *self)) {
    return FIELD(uint8_t, self, 0xc) == 0;
}

/* returns the words vector of the layout this belongs to */
GAME_FN(0x47be30, THISCALL, uint32_t, JapaneseText_GetWords, (uint32_t self)) {
    TextLayout *layout = (TextLayout *)(self - 0x3c4);
    return (uint32_t)(uintptr_t)&layout->words;
}

/* true while the layout's current reading position still has text */
GAME_FN(0x47be40, THISCALL, uint32_t, JapaneseText_HasMoreText, (uint8_t *self)) {
    TextLayout *layout = (TextLayout *)(self - 0x3c4);
    const char *rest = layout->current.text;
    return rest != NULL && *rest != '\0';
}

/* std::vector<int>::operator= written out */
static inline void KeepCurrentStyle_Ints_Assign(Vector *dst, Vector *src) {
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
    KeepCurrentStyle_Ints_Assign(&start->unknown_28, &style->unknown_28);
    CALL(Vector_AssignDwords, &start->unknown_38, &style->unknown_38);
    CALL(Vector_AssignDwords, &start->unknown_48, &style->unknown_48);
    /* bold and what follows it, then align, word_align, line_count, text and the last word */
    for (int i = 0; i < 4; i++)
        FIELD(uint8_t, start, 0x58 + i) = FIELD(uint8_t, style, 0x58 + i);
    for (int i = 0; i < 5; i++)
        FIELD(uint32_t, start, 0x5c + 4 * i) = FIELD(uint32_t, style, 0x5c + 4 * i);
    return style->unknown_6c;
}

GAME_DELETE(0x47c070, JapaneseText_Delete, JapaneseText_Destruct)

/* destructor: resets the interface at 0x3c4, then the base class's */
GAME_FN(0x47c090, THISCALL, uint32_t, JapaneseText_Destruct, (uint8_t *self))
{
    *(volatile uint32_t *)(self ? self + 0x3c4 : 0) = ADDR(TextLayoutRef_BaseVtable);
    guest_shift(4);   /* a jmp */
    return CALL(Text_Destroy, self);
}

/* the style lives at offset 0x10 */
GAME_FN(0x47c0b0, THISCALL, uint32_t, JapaneseText_GetStyle, (uint8_t *self)) {
    return (uint32_t)(self + 0x10);
}

/* returns a pointer to a member subobject at offset 0x3d4 of this */
GAME_FN(0x47c0c0, THISCALL, uint32_t, JapaneseTextBox_GetSurface, (uint8_t *self)) {
    return (uint32_t)(self + 0x3d4);
}

/* draws one piece of text into a temporary image and blits it onto the surface at this+0x3d4, then tears the temporaries down */
GAME_FN(0x47c0d0, THISCALL, uint32_t, JapaneseTextBox_DrawPart, (uint8_t *self, uint32_t source, uint32_t text, uint32_t *point)) {
    uint32_t image[0x64 / 4];
    uint8_t *imageBytes = (uint8_t *)image;

    CALL(TextImage_Init, image);
    CALL(Text_ApplyStyle, self, imageBytes + 0xc, source, &text);
    CALL(TextImage_Draw, image);

    CALL(Blit_DispatchByMode, self + 0x3d4, image, point[0], point[1], 0, 0, 0);

    image[0] = ADDR(TextImage_Vtable);

    CALL(Font_Destruct, imageBytes + 0xc);
    return CALL(CanvasRef_Destruct, image);
}

/* creates the cleared surface at this+0x3d4 and marks the box as needing a redraw */
GAME_FN(0x47c180, THISCALL, uint32_t, JapaneseTextBox_CreateSurface, (uint8_t *self, uint32_t width, uint32_t height)) {
    uint32_t result = VCALL(self + 0x3d4, SURFACE_CREATE_CLEARED, width, height, 0);
    FIELD(uint8_t, self, 0x44e) = 1;
    return result;
}

GAME_DELETE(0x47c1b0, JapaneseTextBox_Delete, JapaneseTextBox_Destruct)

/* Initializes a subobject, overwrites a vtable pointer, then calls another initializer. */
GAME_FN(0x47c1d0, THISCALL, uint32_t, JapaneseTextBox_Destruct, (uint8_t *self)) {
    CALL(Surface_Destruct, (uint8_t *)((uint32_t)self + 0x3d4));
    {
        uint32_t layout = (self != 0) ? (uint32_t)self + 0x3c4 : 0;
        *(volatile uint32_t *)layout = ADDR(TextLayoutRef_BaseVtable);
    }
    return CALL(Text_Destroy, self);
}

/* adjustor thunk: subtracts 0x3c4 from this and tail-jumps to the real method (which takes one stack arg) */
GAME_FN(0x47c2f0, THISCALL, uint32_t, JapaneseText_DeleteThunk, (uint32_t self, uint32_t arg)) {
    return CALL(JapaneseText_Delete, self - 0x3c4, arg);
}

/* adjustor thunk: subtracts 0x3c4 from this and tail-jumps to the real method (which takes one stack arg) */
GAME_FN(0x47c300, THISCALL, uint32_t, JapaneseTextBox_DeleteThunk, (uint8_t *self, uint32_t arg)) {
    return CALL(JapaneseTextBox_Delete, self - 0x3c4, arg);
}
