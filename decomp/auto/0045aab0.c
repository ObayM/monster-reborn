#include "../types/font.h"
#include "../types/text_layout.h"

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
