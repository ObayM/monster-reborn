#include "../pictures.h"
#include "../types/text_layout.h"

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
