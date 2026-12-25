/* Text with tags like <B> and <FONT>, laid out in lines */
#include "../types/font.h"
#include "../pictures.h"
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

/* Lets go of the three word lists and resets the vtable. */
GAME_FN(0x563090, THISCALL, void, TextStyle_Destroy, (TextStyle *style)) {
    style->vtbl = ADDR(TextStyle_StaticVtable);
    CALL(Mem_Free, style->unknown_48.first);
    style->unknown_48.first = NULL;
    style->unknown_48.last = NULL;
    style->unknown_48.end = NULL;
    CALL(Mem_Free, style->unknown_38.first);
    style->unknown_38.first = NULL;
    style->unknown_38.last = NULL;
    style->unknown_38.end = NULL;
    CALL(Mem_Free, style->unknown_28.first);
    style->unknown_28.first = NULL;
    style->unknown_28.last = NULL;
    style->unknown_28.end = NULL;
}

/* Letter size, the line height follows from it. */
GAME_FN(0x5630f0, THISCALL, void, TextStyle_SetSize, (TextStyle *style, uint32_t value)) {
    style->base_size = value;
    style->size = value;
    style->min_line_height = style->line_gap + value;
}

/* Starts at the beginning of this string. */
GAME_FN(0x563110, THISCALL, void, TextStyle_SetText, (TextStyle *style, uint32_t value)) {
    style->text = (const char *)value;
    style->unknown_6c = value;
}

/* Bytes read so far. */
GAME_FN(0x563120, THISCALL, uint32_t, TextStyle_GetPosition, (TextStyle *style)) {
    return (uint32_t)style->text - style->unknown_6c;
}

/* Sets the read position to unknown_6c plus delta. */
GAME_FN(0x563130, THISCALL, uint32_t, TextStyle_SetPosition, (TextStyle *style, int32_t delta)) {
    uint32_t position = style->unknown_6c + delta;
    style->text = (const char *)position;
    return position;
}

/* an empty std::vector: the allocator byte from the caller's frame, no elements yet */
static void Vector_Empty(Vector *vector, uint8_t alloc) {
    vector->alloc = alloc;
    vector->first = NULL;
    vector->last = NULL;
    vector->end = NULL;
}

/* fills a new text layout with its default styles, empty word lists and default colors */
GAME_FN(0x563140, THISCALL, TextLayout *, Text_Init, (TextLayout *layout)) {
    CALL(TextStyle_Init, &layout->start);
    CALL(TextStyle_Init, &layout->current);

    uint8_t empty_alloc = ORIG_STACK(uint8_t, 0xf);
    Vector_Empty(&layout->words, empty_alloc);

    CALL(Array_ConstructEach, layout->unknown_fc, 0x10, 0x10, AT_Vector_ConstructElement, AT_Vector_Free);

    empty_alloc = ORIG_STACK(uint8_t, 0xf);
    Vector_Empty(&layout->unknown_1fc, empty_alloc);
    Vector_Empty(&FIELD(Vector, layout, 0x354), empty_alloc);
    Vector_Empty(&FIELD(Vector, layout, 0x364), empty_alloc);

    layout->object.obj = NULL;
    layout->object.vtbl = ADDR(TextObjectRef_Vtable);
    layout->object.prev = NULL;
    layout->object.next = NULL;

    layout->strings.obj = NULL;
    layout->strings.vtbl = ADDR(StringListRef_Vtable);
    layout->strings.prev = NULL;
    layout->strings.next = NULL;

    layout->picture.obj = NULL;
    layout->picture.vtbl = ADDR(TextPictureRef_Vtable);
    layout->picture.prev = NULL;
    layout->picture.next = NULL;

    layout->vtbl = ADDR(Text_Vtable);
    layout->unknown_20c[0] = 0;
    layout->unknown_20c[0x100] = 1;
    layout->pending_char = 0;
    layout->pending_result = 0;
    layout->override_style = 0;
    layout->override_color = 0x808080;
    layout->override_384 = 0xffffffff;
    layout->pushed_text = NULL;
    uint32_t *slots = (uint32_t *)&layout->unknown_20c[0x108];
    for (uint32_t i = 0; i < 0x10; i++) {
        slots[i] = 0;
    }
    layout->vertical = 0;
    return layout;
}

GAME_DELETE(0x5632d0, Text_Delete, Text_Destroy)

/* tears a text layout down: unlinks its shared refs and frees every buffer it holds */
GAME_FN(0x5632f0, THISCALL, uint32_t, Text_Destroy, (TextLayout *self)) {
    SharedRef *ref = &self->picture;

    self->vtbl = ADDR(Text_Vtable);

    ref->vtbl = ADDR(TextPictureRef_Vtable);
    SHARED_REF_LEAVE(ref, VCALL(obj, 4, 1))
    ref->vtbl = ADDR(BaseRef_Vtable);

    ref = &self->strings;
    ref->vtbl = ADDR(StringListRef_Vtable);
    SHARED_REF_LEAVE(ref, CALL(StringList_Delete, obj, 1))
    ref->vtbl = ADDR(BaseRef_Vtable);

    ref = &self->object;
    ref->vtbl = ADDR(TextObjectRef_Vtable);
    CALL(SharedRef_Release, ref);
    ref->vtbl = ADDR(BaseRef_Vtable);

    CALL(String_Tidy, &FIELD(String, self, 0x364), 1);

    /* two buffers the header doesn't name: the pointer with its count and room */
    CALL(Mem_Free, FIELD(uint32_t, self, 0x358));
    FIELD(uint32_t, self, 0x358) = 0;
    FIELD(uint32_t, self, 0x35c) = 0;
    FIELD(uint32_t, self, 0x360) = 0;

    CALL(Mem_Free, self->unknown_1fc.first);
    self->unknown_1fc.first = NULL;
    self->unknown_1fc.last = NULL;
    self->unknown_1fc.end = NULL;

    CALL(Array_DestructEach, (uint32_t)(uintptr_t)self->unknown_fc, 0x10, 0x10, AT_Vector_Free);

    for (uint8_t *slot = self->words.first, *end = self->words.last; slot != end; slot += 8)
        CALL(ThreadTable_FreeSlot, slot);
    CALL(Mem_Free, self->words.first);
    self->words.first = NULL;
    self->words.last = NULL;
    self->words.end = NULL;

    CALL(TextStyle_Destroy, &self->current);
    return CALL(TextStyle_Destroy, &self->start);
}

/* one letter or picture of the laid out text, as kept in layout->words */
typedef struct Sign {
    uint8_t owns;
    struct rect *box;
} Sign;

/* a std::vector as this function keeps it on the stack */
struct list { uint8_t made; uint8_t *first, *last, *end; };

/* the layout starts over from the start style */
static void copy_style(uint8_t *self)
{
    uint32_t *to = (uint32_t *)(self + 0x80), *from = (uint32_t *)(self + 0x10);
    for (int i = 0; i < 9; i++) to[i] = from[i];
    for (int i = 0x34; i < 0x64; i += 0x10) CALL(Vector_AssignDwords, self + 0x70 + i, self + i);
    for (int i = 0x64; i < 0x68; i++) self[0x70 + i] = self[i];
    for (int i = 0x68; i < 0x7c; i += 4) FIELD(uint32_t, self, 0x70 + i) = FIELD(uint32_t, self, i);
}

#define UNKNOWN_354 (&FIELD(Vector, layout, 0x354))
#define TAB_COUNT FIELD(int32_t, layout, 0x310)

/* Sets the text: works out where every sign goes, line by line, then draws them. Returns an error, or 0. */
GAME_FN(0x5634c0, THISCALL, uint32_t, Text_Set, (uint8_t *self, int sign))
{
    TextLayout *layout = (TextLayout *)self;
    TextStyle *style = &layout->current;
    struct list bold, raised;   /* a byte and a word_align for every sign */
    struct rect box, *at;
    int start = 0, widest = 0, indent = 0, shift = 0, line_height = 0, line_width = 0, height = 0, next;
    uint8_t broken = 0;
    uint32_t read, code;

    copy_style(self);
    CALL(Vector_EraseTail32, &layout->unknown_1fc, layout->unknown_1fc.first, layout->unknown_1fc.last);
    TAB_COUNT = 0;
    CALL(Vector_EraseOwned, &layout->words, layout->words.first, layout->words.last);
    CALL(Vector_EraseTail32, UNKNOWN_354, UNKNOWN_354->first, UNKNOWN_354->last);
    bold.made = raised.made = (uint8_t)sign;
    bold.first = bold.last = bold.end = raised.first = raised.last = raised.end = 0;

    for (;;) {
        int align = style->align;
        read = CALL(Text_MeasureNext, layout, &box);
        uint8_t breaks = CALL(String_ContainsToken, layout, FIELD(uint32_t, layout, 0x37c));
        uint8_t full = box.right + line_width + indent > style->width;
        if (!read && full && breaks && !broken) {
            code = CALL(TextParser_NextToken, layout, &next);
            if (code)
                next = -1;
            layout->pending_char = next;
            layout->pending_result = code;
            if (code || !(uint8_t)CALL(String_ContainsToken, layout, next)) {
                broken = 1;
                full = 0;
            }
        }

        /* the line is done: align it and put every sign at its height */
        if (full || read == 1 || read == 2) {
            broken = 0;
            if (align == 0)
                shift = indent;
            else if (align == 1)
                shift = (style->width - line_width) >> 1;
            else if (align == 2)
                shift = style->width - line_width;

            int x = shift;
            Sign *signs;
#define SIGNS() (signs = (Sign *)layout->words.first)
#define SIGN_COUNT ((int)(layout->words.last - layout->words.first) >> 3)
            for (uint32_t i = start; SIGNS() && i < (uint32_t)SIGN_COUNT; i++) {
                at = signs[i].box;
                int width = at->right;
                at->left += x;
                at->right += x;
                if (at->right > widest)
                    widest = at->right;
                x += style->word_gap + width - 4;

                int rise = ((int *)raised.first)[i];
                if (rise == 1) {
                    int gap = (line_height - at->bottom) / 2;
                    at->top += gap + height;
                    at->bottom = line_height - gap + height;
                } else if (rise == (layout->vertical ? 2 : 0)) {
                    at->top += line_height - at->bottom + height;
                    at->bottom = line_height + height;
                } else if (rise == (layout->vertical ? 0 : 2)) {
                    at->top += height;
                    at->bottom += height;
                }
                at->right -= 4;
                if (bold.first[i])
                    at->right += 2;
            }
            start = SIGNS() ? SIGN_COUNT : 0;

            if (line_height)
                height += style->line_gap + line_height;
            else if (read != 2)
                height += style->min_line_height;
            int tabs = TAB_COUNT;
            shift = line_height = line_width = 0;
            if (tabs) {
                TAB_COUNT = 0;
                indent = (style->word_gap + box.right - 4) * tabs;
            }
        }

        if (read == 1)
            continue;
        if (read)
            break;
        line_width += style->word_gap + box.right - 4;
        int tall = layout->unknown_04[0] ? box.bottom + 2 : box.bottom;
        if (line_height < tall)
            line_height = tall;
        if (line_height < style->min_line_height)
            line_height = style->min_line_height;
        at = (struct rect *)CALL(Mem_Alloc, sizeof(struct rect));
        *at = box;
        CALL(Vector_PushOwned, &layout->words, at != 0, at);
        CALL(Vector_InsertBytes, &bold, bold.last, 1, layout->unknown_04);
        CALL(Vector_InsertN32, &raised, raised.last, 1, &style->word_align);
    }

    code = read;
    if (read == 2) {
        code = 0;
        if ((uint8_t)sign) {
            if (height && widest) {
                int w = widest, h = height;
                if (layout->vertical)
                    w = height, h = widest;
                VCALL(layout, TEXTLAYOUT_ARRANGE_ROWS, w, h);
                copy_style(self);
                Vector *kept = &layout->unknown_1fc;
                uint32_t last = CALL(Vector_CopyDwords, kept->last, kept->last, kept->first);
                CALL_THIS(AT_Vector8_DestroyNothing, kept, last, kept->last);
                kept->last = (uint8_t *)last;

                for (Sign *place = (Sign *)layout->words.first;;) {
                    code = CALL(TextParser_NextToken, layout, &sign);
                    if (code == 1)
                        continue;
                    if (code) {
                        if (code == 2)
                            code = 0;
                        break;
                    }
                    at = place->box;
                    if (layout->vertical) {
                        int left = at->left;
                        at->left = w - at->bottom;
                        at->bottom = at->right;
                        at->right = w - at->top;
                        at->top = left;
                    }
                    int picture = -1 - sign;    /* a negative sign is a picture */
                    if (picture < 0) {
                        VCALL(layout, 0x8, style, sign, at);
                    } else {
                        uint32_t pictures = (uint32_t)layout->object.obj;
                        if (FIELD(int, pictures, 0x20) <= picture) {
                            code = 1;
                            break;
                        }
                        uint32_t image = CALL(Array_GetElem, FIELD(uint32_t, pictures, 8) + picture * 20, 0);
                        at = place->box;
                        VCALL(layout, TEXTLAYOUT_ADD_TEXT, image, at->left, at->top);
                    }
                    place++;
                }
            } else {
                Vector *words = &layout->words;
                uint32_t last = CALL(Vector8_MoveArrays, words->last, words->last, words->first);
                CALL_THIS(AT_Vector_FreeOwnedRange, words, last, words->last);
                words->last = (uint8_t *)last;
                VCALL(layout, TEXTLAYOUT_ARRANGE_ROWS, 1, 1);
            }
        }
    }

    CALL(Mem_Free, raised.first);
    guest_shift(-4);
    CALL(Mem_Free, bold.first);
    guest_shift(4);
    return code;
}

/* Scans the character string on the object and returns whether any token matches the supplied value. */
GAME_FN(0x563c60, THISCALL, uint32_t, String_ContainsToken, (void *self, uint32_t token)) {
    String *str = &FIELD(String, self, 0x364);
    uint32_t code = str->length;

    if (code != 0) {
        const char *text = String_Text(str);

        code = (code & 0xffffff00u) | (uint8_t)*text;
        if ((uint8_t)code != 0) {
            for (;;) {
                code &= 0xffu;
                text++;
                /* a lead byte means the character has a second byte */
                if ((Codepage_LeadByteFlags[code] & 4u) != 0) {
                    code |= (uint32_t)(int32_t)(signed char)*text << 8;
                    text++;
                }

                if (code == token)
                    return (code & 0xffffff00u) | 1u;

                code = (code & 0xffffff00u) | (uint8_t)*text;
                if ((uint8_t)code == 0)
                    break;
            }
        }
    }

    return code & 0xffffff00u;
}

/* lets go of a string's text and empties it */
#define RELEASE(string) \
    do { \
        uint32_t text_ptr = (uint32_t)(string).text; \
        if (text_ptr != 0) { \
            uint8_t users = *(uint8_t *)(text_ptr - 1); \
            if (users != 0 && users != 0xff) \
                *(uint8_t *)(text_ptr - 1) = users - 1; \
            else \
                CALL(Mem_Free, text_ptr - 1); \
        } \
        String_Reset(&(string)); \
    } while (0)

/* Reads the next letter or picture and gives its size, 1 to 3 for a tag or the end, -1 if it fails. */
GAME_FN(0x563cc0, THISCALL, int32_t, Text_MeasureNext, (uint8_t *self, void *rect)) {
    TextLayout *layout = (TextLayout *)self;
    String face_name = {0};
    String at_name = {0};
    Font font = {0};
    uint32_t height = 0, width = 0;

    layout->unknown_04[0] = 0;
    uint32_t result = CALL(TextParser_NextToken, self, layout->unknown_37c);
    if (result != 0)
        return result;

    /* a negative token is a picture, -1 the first one */
    int32_t picture_index = -1 - FIELD(uint32_t, layout->unknown_37c, 0);
    if (picture_index >= 0) {
        uint8_t *pictures = (uint8_t *)layout->object.obj;
        if (FIELD(int32_t, pictures, 0x20) <= picture_index)
            return -1;
        uint8_t *picture = (uint8_t *)CALL(Array_GetElem, FIELD(uint32_t, pictures, 0x8) + picture_index * 20, 0);
        uint32_t bottom = FIELD(uint32_t, picture, 0x10) - FIELD(uint32_t, picture, 0x8);
        uint32_t right = FIELD(uint32_t, picture, 0xc) - FIELD(uint32_t, picture, 0x4) + 2;
        WIN32(SetRect, rect, 0, 0, right, bottom);
        layout->unknown_04[0] = 1;
        return 0;
    }

    CALL(Font_Construct, &font);
    CALL(Text_ApplyStyle, self, &font, &layout->current, layout->unknown_37c);

    const char *letter = String_Text(&font.face);
    face_name.alloc = ORIG_STACK(uint8_t, 0xf); /* the empty allocator's byte, whatever was on the stack */
    CALL(String_Tidy, &face_name, 0);

    uint32_t length = 0;
    while (letter[length] != 0)
        length++;

    if ((CALL(String_Reserve, &face_name, length, 1) & 0xff) != 0) {
        char *out = face_name.text;
        for (uint32_t i = 0; i < length; i++)
            out[i] = letter[i];
        face_name.length = length;
        out[length] = 0;
    }

    /* vertical text is measured with the @ version of the face */
    if (layout->vertical != 0 && (face_name.length == 0 || *String_Text(&face_name) != '@')) {
        CALL(Font_SetFace, &font, CALL(String_Prepend, &at_name, '@', &face_name));
        RELEASE(at_name);
    }

    if (CALL(Font_Measure, &font, &width, &height) != 0) {
        RELEASE(face_name);
        CALL(Font_Destruct, &font);
        return -1;
    }

    WIN32(SetRect, rect, 0, 0, width, height);
    CALL(Font_SetFace, &font, &face_name);
    RELEASE(face_name);
    CALL(Font_Destruct, &font);
    return 0;
}

/* width to color */
static void copy_measures(TextStyle *to, const TextStyle *from)
{
    to->width = from->width;
    to->line_gap = from->line_gap;
    to->min_line_height = from->min_line_height;
    to->word_gap = from->word_gap;
    FIELD(uint32_t, to, 0x14) = FIELD(uint32_t, from, 0x14);
    to->base_size = from->base_size;
    to->font = from->font;
    to->size = from->size;
    to->color = from->color;
}

/* bold to the end */
static void copy_settings(TextStyle *to, const TextStyle *from)
{
    to->bold = from->bold;
    to->unknown_59[0] = from->unknown_59[0];
    to->unknown_59[1] = from->unknown_59[1];
    to->unknown_59[2] = from->unknown_59[2];
    to->align = from->align;
    to->word_align = from->word_align;
    to->line_count = from->line_count;
    to->text = from->text;
    to->unknown_6c = from->unknown_6c;
}

/* std::vector<uint32_t> operator=, written out here */
static void assign_vector(Vector *to, Vector *from)
{
    if (to == from)
        return;

    uint32_t source_count = CALL(Vector_Size, from);
    uint32_t dest_count = CALL(Vector_Size, to);
    if (source_count <= dest_count) {
        uint32_t copy_end = CALL(Vector_CopyDwords, from->first, from->last, to->first);
        CALL_THIS(AT_Vector8_DestroyNothing, to, copy_end, to->last);
        int32_t count = CALL(Vector_Size, from);
        to->last = to->first + count * 4;
        return;
    }

    uint32_t source_count_now = CALL(Vector_Size, from);
    if (source_count_now > (uint32_t)CALL(Vector_Capacity, to)) {
        CALL_THIS(AT_Vector8_DestroyNothing, to, to->first, to->last);
        CALL(Mem_Free, to->first);
        int32_t count = CALL(Vector_Size, from);
        if (count < 0)
            count = 0;
        uint8_t *buffer = (uint8_t *)CALL(Mem_Alloc, count * 4);
        to->first = buffer;
        uint32_t copy_end = CALL(Vector_CopyDwordsTo, from->first, from->last, buffer);
        to->last = (uint8_t *)copy_end;
        to->end = (uint8_t *)copy_end;
    } else {
        uint8_t *source_first = from->first;
        int32_t dest_used = CALL(Vector_Size, to);
        uint8_t *split = source_first + dest_used * 4;
        CALL(Vector_CopyDwords, from->first, split, to->first);
        CALL(Vector_CopyDwordsTo, split, from->last, to->last);
        int32_t source_used = CALL(Vector_Size, from);
        to->last = to->first + source_used * 4;
    }
}

/* Reads tags and letters up to this position, 1 if the text has an error. */
GAME_FN(0x563f70, THISCALL, int32_t, Text_SkipTo, (uint8_t *self, int32_t target))
{
    TextLayout *layout = (TextLayout *)self;
    TextStyle *start = &layout->start;
    TextStyle *current = &layout->current;
    uint32_t *token = (uint32_t *)((uint8_t *)guest_frame() + 0xc);

    *token = (uint32_t)self;

    /* the parser works on a copy of the start style */
    copy_measures(current, start);
    CALL(Vector_AssignDwords, &current->unknown_28, &start->unknown_28);
    CALL(Vector_AssignDwords, &current->unknown_38, &start->unknown_38);
    CALL(Vector_AssignDwords, &current->unknown_48, &start->unknown_48);
    copy_settings(current, start);
    CALL(TextStyle_SetPosition, current, 0);

    if ((int32_t)CALL(TextStyle_GetPosition, current) < target) {
        do {
            if (CALL(TextParser_NextToken, self, token) == 3)
                return 1;
        } while ((int32_t)CALL(TextStyle_GetPosition, current) < target);
    }

    /* the style reached by parsing becomes the start style */
    copy_measures(start, current);
    assign_vector(&start->unknown_28, &current->unknown_28);
    CALL(Vector_AssignDwords, &start->unknown_38, &current->unknown_38);
    CALL(Vector_AssignDwords, &start->unknown_48, &current->unknown_48);
    copy_settings(start, current);
    return 0;
}

/* parse next token/char from the HTML-like text cursor; 0=char, 1=BR, 2=end/HR, 3=error */
GAME_FN(0x5641f0, THISCALL, uint32_t, TextParser_NextToken, (TextLayout *layout, uint32_t *out))
{
    /* a character the previous call split in two is handed out whole first */
    if (layout->pending_char != 0) {
        *out = layout->pending_char;
        uint32_t result = layout->pending_result;
        layout->pending_char = 0;
        return result;
    }

    if (layout->pushed_text != NULL) {
        const char *pushed = layout->pushed_text;
        uint32_t ch = (uint32_t)*(const uint8_t *)pushed;
        *out = ch;
        pushed = layout->pushed_text + 1;
        layout->pushed_text = pushed;
        if ((Codepage_LeadByteFlags[ch & 0xff] & 4) != 0) {
            ch = ch | ((uint32_t)*(const uint8_t *)pushed << 8);
            *out = ch;
            pushed = layout->pushed_text + 1;
            layout->pushed_text = pushed;
        }
        if (*pushed == 0)
            layout->pushed_text = NULL;
        return 0;
    }

    TextStyle *style = &layout->current;
    char **cursor = (char **)&style->text;

main_loop:
    if (*(uint8_t *)*cursor == 0)
        return 2;

    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5eb5d8, "<BR>")) & 0xff) != 0)
        return 1;
    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe94, "</P>")) & 0xff) != 0) {
        style->align = 0;
        return 1;
    }
    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe8c, "<HR>")) & 0xff) != 0)
        return 2;
    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe88, "<B>")) & 0xff) != 0) {
        style->bold = 1;
        goto main_loop;
    }
    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe80, "</B>")) & 0xff) != 0) {
        style->bold = 0;
        goto main_loop;
    }

    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe78, "<FONT")) & 0xff) != 0) {
        /* remember font, size and color so </FONT> can put them back */
        Vector *font_stack = &style->unknown_28;
        Vector *size_stack = &style->unknown_38;
        Vector *color_stack = &style->unknown_48;
        CALL(Vector_InsertN32, font_stack, font_stack->last, 1, &style->font);
        CALL(Vector_InsertN32, size_stack, size_stack->last, 1, &style->size);
        CALL(Vector_InsertN32, color_stack, color_stack->last, 1, &style->color);

        for (;;) {
            if (CALL(Text_AtEnd, cursor) != 0)
                return 3;
            if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe70, "size=")) & 0xff) != 0) {
                int32_t size_arg;
                if (CALL(TextLayout_ParseQuotedInt, cursor, &size_arg) != 0)
                    return 3;
                uint32_t base_size = style->base_size;
                int32_t scaled_size;
                if ((uint32_t)size_arg + 4 > 8) {
                    scaled_size = (int32_t)(base_size * (uint32_t)size_arg);
                } else {
                    switch (size_arg) {
                    case -4: scaled_size = (int32_t)base_size / 4; break;
                    case -3: scaled_size = (int32_t)base_size / 3; break;
                    case -2: scaled_size = (int32_t)base_size / 2; break;
                    case -1: scaled_size = (int32_t)(base_size << 1) / 3; break;
                    case 0:  scaled_size = (int32_t)base_size; break;
                    case 1:  scaled_size = (int32_t)(base_size * 3u) / 2; break;
                    case 2:  scaled_size = (int32_t)(base_size << 1); break;
                    case 3:  scaled_size = (int32_t)(base_size * 3u); break;
                    case 4:  scaled_size = (int32_t)(base_size << 2); break;
                    default: scaled_size = (int32_t)(base_size * (uint32_t)size_arg); break;
                    }
                }
                style->size = scaled_size;
                continue;
            }
            if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe68, "color=")) & 0xff) != 0) {
                if (CALL(TextLayout_ParseQuotedColor, cursor, &style->color) != 0)
                    return 3;
                continue;
            }
            if ((CALL(TextLayout_MatchTag, cursor, (const char *)ADDR(TextLayout_TagEndChar)) & 0xff) != 0)
                break;
        }
        goto main_loop;
    }

    if ((CALL(TextLayout_MatchTag, cursor, (const char *)STR(0x5ebe5c, "</FONT>")) & 0xff) != 0) {
        Vector *font_stack = &style->unknown_28;
        if (font_stack->first != NULL) {
            uint8_t *last = font_stack->last;
            if (((uint32_t)(last - font_stack->first) & 0xfffffffcu) != 0) {
                style->font = *(uint32_t *)(font_stack->last - 4);
                font_stack->last = font_stack->last - 4;
                Vector *size_stack = &style->unknown_38;
                style->size = *(uint32_t *)(size_stack->last - 4);
                size_stack->last = size_stack->last - 4;
                Vector *color_stack = &style->unknown_48;
                style->color = *(uint32_t *)(color_stack->last - 4);
                color_stack->last = color_stack->last - 4;
            }
        }
        goto main_loop;
    }

    {
        uint32_t ch = (uint32_t)*(const uint8_t *)style->text;
        *out = ch;
        const char *next = style->text + 1;
        style->text = next;
        if (*out == '\n')
            goto main_loop;
        if (*out == '\r') {
            style->line_count = style->line_count + 1;
            goto main_loop;
        }
        if ((Codepage_LeadByteFlags[*out & 0xff] & 4) == 0)
            return 0;
        *out = *out | ((uint32_t)*(const uint8_t *)next << 8);
        style->text = style->text + 1;
        return 0;
    }
}

/* Moves the pointer past any spaces. */
GAME_FN(0x564680, STDCALL, uint32_t, Text_AtEnd, (uint8_t **text)) {
    return CALL(Parse_SkipSpace, text);
}

/* Gives a letter's string the font, size, weight and color of the text at this point, then sets mode 4. */
GAME_FN(0x564690, THISCALL, uint32_t, Text_ApplyStyle,
        (uint8_t *self, uint8_t *target, uint8_t *src, const char *str)) {
    TextLayout *layout = (TextLayout *)self;
    TextStyle *style = (TextStyle *)src;
    uint32_t stale = ORIG_STACK(uint32_t, 0x14);

    uint32_t length = 0;
    while (str[length] != '\0')
        length++;

    String copy;
    /* only the low byte of the address is new, the rest is whatever the slot held */
    FIELD(uint32_t, &copy, 0) = (stale & 0xffffff00u) | ((uint32_t)str & 0xffu);
    String_Reset(&copy);
    if ((CALL(String_Reserve, &copy, length, 1) & 0xffu) != 0) {
        char *out = copy.text;
        for (uint32_t i = 0; i < length; i++)
            out[i] = str[i];
        copy.length = length;
        out[length] = '\0';
    }
    CALL(String_Assign, target, &copy);
    if (copy.text != NULL) {
        uint8_t *users = (uint8_t *)copy.text;
        uint8_t uses = users[-1];
        if (uses == 0 || uses == 0xff)
            CALL(Mem_Free, users - 1);
        else
            users[-1] = uses - 1;
    }
    String_Reset(&copy);

    CALL(Font_SetWeight, target, style->bold != 0 ? 700u : 400u);
    uint32_t last_value = style->size;
    CALL(Font_SetHeight, target, last_value);
    CALL(Font_SetFaceByIndex, target, style->font);

    if (layout->override_style == 0) {
        CALL(Font_SetColor, target, style->color);
        last_value = FIELD(uint32_t, style, 0x14);
        CALL(Font_SetShadowColor, target, last_value);
    } else {
        CALL(Font_SetColor, target, layout->override_color);
        CALL(Font_SetShadowColor, target, layout->override_384);
    }

    /* the original keeps one register alive across these calls, so the high bytes of
     * each argument come from the value before it, or from the callee's return */
    uint32_t italic_arg = (last_value & 0xffffff00u) | (uint32_t)style->unknown_59[0];
    uint32_t italic_ret = CALL(Font_SetItalic, target, italic_arg);
    uint32_t underline_arg = (italic_ret & 0xffffff00u) | (uint32_t)style->unknown_59[1];
    CALL(Font_SetUnderline, target, underline_arg);
    uint32_t strikeout_arg = ((uint32_t)target & 0xffffff00u) | (uint32_t)style->unknown_59[2];
    CALL(Font_SetStrikeout, target, strikeout_arg);

    return CALL(Font_SetQuality, target, 4);
}

GAME_FN(0x564800, CDECLCALL, uint32_t *, Vector_CopyDwords, (uint32_t *first, uint32_t *last, uint32_t *dest)) {
    if (first == last)
        return dest;
    while (first != last) {
        *dest = *first;
        first++;
        dest++;
    }
    return dest;
}

GAME_EMPTY_INIT(0x564830, Text_StaticInit)
