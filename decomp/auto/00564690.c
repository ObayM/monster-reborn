#include "../types/text_layout.h"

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
