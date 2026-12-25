#include "../types/text_layout.h"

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
