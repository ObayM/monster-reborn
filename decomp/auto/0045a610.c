#include "../types/text_layout.h"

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
