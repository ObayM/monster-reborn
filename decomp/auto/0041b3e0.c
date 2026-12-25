#include "../types/font.h"

static void Str_Construct(void *s) { CALL(String_Tidy, s, 0); }
static void Str_Destroy(void *s) { CALL(String_Tidy, s, 1); }
static uint32_t Text_Length(const char *text) { uint32_t n = 0; while (text[n]) n++; return n; }
static void Str_Set(void *s, const char *text) { CALL(String_AssignN, s, text, Text_Length(text)); }
static void Str_Append(void *s, const char *text) { CALL(String_AppendN, s, text, Text_Length(text)); }

/* Builds the card info HTML text (name, type, description, ATK/DEF) for the selected card and refreshes the display */
GAME_FN(0x41b3e0, THISCALL, void, CardInfo_Refresh, (void *self)) {
    uint8_t *me = (uint8_t *)self;
    uint32_t tail[4], color_text[4], font_open[4], joined_a[4], joined_b[4];
    uint32_t previous_card = FIELD(uint32_t, me, 0x14);
    uint32_t card = FIELD(uint32_t, me, 0x10);
    uint8_t *html = me + 0xa8;
    const char *text;
    uint32_t length, html_length;

    if (previous_card == card) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, me, 0xc8), 0x10), me + 0xc8, 1);
        return;
    }
    FIELD(uint32_t, me, 0x14) = card;
    if (CALL(Card_IsMonster, card) != 0) {
        Font *stats_font = (Font *)(me + 0x15c);
        uint32_t value;
        uint32_t defense, attack;
        CALL(Font_SetShadowColor, stats_font, 0xffffffff);
        value = CALL(Language_AdjustId, 0);
        CALL(Font_SetFaceByIndex, stats_font, value);
        value = (uint16_t)CALL(Language_Get);
        value = (7 - (value == 0 ? 1 : 0)) * 2;
        CALL(Font_SetHeight, stats_font, value);
        CALL(Font_SetWeight, stats_font, 0x2bc);
        CALL(Font_SetColor, stats_font, FIELD(uint32_t, me, 0x1d8));
        defense = CALL(Card_Defense, card) & 0xffff;
        attack = CALL(Card_Attack, card) & 0xffff;
        CALL(String_Format, stats_font, (const char *)STR(0x5eb914, "ATK/%4d DEF/%4d"), attack, defense);
        CALL(TextSprite_Draw, me + 0xdc);
    }

    Str_Construct(tail);
    Str_Set(tail, (const char *)STR(0x5eb90c, "\"><B>"));
    text = (const char *)CALL(Color_FormatHex, FIELD(uint32_t, me, 0x1cc));
    Str_Construct(color_text);
    Str_Set(color_text, text);
    Str_Construct(font_open);
    Str_Set(font_open, (const char *)STR(0x5eb8fc, "<FONT color=\"#"));
    length = CALL(String_Concat, joined_a, font_open, color_text);
    length = CALL(String_Concat, joined_b, length, tail);
    CALL(String_AssignSub, html, length, 0, String_NoPosition);
    Str_Destroy(joined_b);
    Str_Destroy(joined_a);
    Str_Destroy(font_open);
    Str_Destroy(color_text);
    Str_Destroy(tail);

    text = (const char *)CALL(Card_Name, card);
    Str_Append(html, text);
    Str_Append(html, (const char *)STR(0x5eb8ec, "</B></FONT><BR>"));

    if (CALL(Card_IsMonster, card) != 0) {
        Str_Construct(tail);
        Str_Set(tail, (const char *)STR(0x5eb8e8, "\">["));
        text = (const char *)CALL(Color_FormatHex, FIELD(uint32_t, me, 0x1d0));
        Str_Construct(color_text);
        Str_Set(color_text, text);
        Str_Construct(font_open);
        Str_Set(font_open, (const char *)STR(0x5eb8fc, "<FONT color=\"#"));
        length = CALL(String_Concat, joined_a, font_open, color_text);
        length = CALL(String_Concat, joined_b, length, tail);
        CALL(String_AppendSub, html, length, 0, String_NoPosition);
        Str_Destroy(joined_b);
        Str_Destroy(joined_a);
        Str_Destroy(font_open);
        Str_Destroy(color_text);
        Str_Destroy(tail);
        length = CALL(Card_Type, card) & 0xffff;
        text = (const char *)CALL(Card_TypeText, length);
        Str_Append(html, text);
        Str_Append(html, (const char *)STR(0x5eb8d8, "]</FONT><BR>"));
    }

    Str_Construct(tail);
    Str_Set(tail, (const char *)ADDR(CardInfo_ColorTagSuffix));
    text = (const char *)CALL(Color_FormatHex, FIELD(uint32_t, me, 0x1d4));
    Str_Construct(color_text);
    Str_Set(color_text, text);
    Str_Construct(font_open);
    Str_Set(font_open, (const char *)STR(0x5eb8fc, "<FONT color=\"#"));
    length = CALL(String_Concat, joined_a, font_open, color_text);
    length = CALL(String_Concat, joined_b, length, tail);
    CALL(String_AppendSub, html, length, 0, String_NoPosition);
    Str_Destroy(joined_b);
    Str_Destroy(joined_a);
    Str_Destroy(font_open);
    Str_Destroy(color_text);
    Str_Destroy(tail);

    text = (const char *)CALL(Card_Text, card);
    Str_Append(html, text);

    length = Text_Length((const char *)STR(0x5eb8c8, "</FONT><HR>"));
    html_length = FIELD(uint32_t, html, 8);
    if (!((String_NoPosition - html_length) > length)) {
        CALL(String_ThrowLengthError);
    }
    if (length != 0) {
        uint32_t new_length = FIELD(uint32_t, html, 8) + length;
        if ((uint8_t)CALL(String_Reserve, html, new_length, 0) != 0) {
            char *dst = FIELD(char *, html, 4) + FIELD(uint32_t, html, 8);
            const char *src = (const char *)STR(0x5eb8c8, "</FONT><HR>");
            uint32_t i;
            for (i = 0; i < length; i++) dst[i] = src[i];
            CALL(String_SetLength, html, new_length);
        }
    }

    {
        uint32_t style_text = FIELD(uint32_t, html, 4);
        uint32_t text_arg = ADDR(String_Empty);
        uint8_t *style;
        if (style_text != 0) text_arg = style_text;
        CALL(TextStyle_SetText, FIELD(uint32_t, me, 0xbc), text_arg);
        style = (uint8_t *)FIELD(uint32_t, me, 0xbc);
        FIELD(uint32_t, style, 0x1c) = CALL(Language_AdjustId, 1);
        length = FIELD(uint32_t, me, 0x1c4) - FIELD(uint32_t, me, 0x1bc);
        FIELD(uint32_t, FIELD(uint32_t, me, 0xbc), 4) = length;
        CALL(TextStyle_SetSize, FIELD(uint32_t, me, 0xbc), 0xe);
    }
    {
        uint8_t *layout = me + 0xc8;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, layout, 0), 4), layout, FIELD(uint32_t, me, 0xbc));
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, layout, 0), 0xc), layout);
    }
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, me, 0), 0x10), me);
    if ((int32_t)previous_card > 0) {
        uint32_t list = (uint32_t)CardArt_FullList;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, list, 0), 0xc), list, previous_card);
    }
}
