#include "../types/card_info.h"
#include "../types/font.h"
#include "../types/text_layout.h"

static void Str_Construct(void *s) { CALL(String_Tidy, s, 0); }
static void Str_Destroy(void *s) { CALL(String_Tidy, s, 1); }
static uint32_t Text_Length(const char *text) { uint32_t n = 0; while (text[n]) n++; return n; }
static void Str_Set(void *s, const char *text) { CALL(String_AssignN, s, text, Text_Length(text)); }
static void Str_Append(void *s, const char *text) { CALL(String_AppendN, s, text, Text_Length(text)); }

/* Builds the card info HTML text (name, type, description, ATK/DEF) for the selected card and refreshes the display */
GAME_FN(0x41b3e0, THISCALL, void, CardInfo_Refresh, (CardInfo *self)) {
    String tail, color_text, font_open, joined_a, joined_b;
    String *html = &self->html;
    const char *text;
    uint32_t length;
    int32_t previous_card = self->shown_card;
    int32_t card = self->card;

    if (previous_card == card) {
        VCALL(&self->text_layout, 0x10, 1);
        return;
    }
    self->shown_card = card;

    if (CALL(Card_IsMonster, card) != 0) {
        Font *stats_font = (Font *)&self->text_sprite[0x80];
        uint32_t attack, defense;
        CALL(Font_SetShadowColor, stats_font, 0xffffffff);
        uint32_t face = CALL(Language_AdjustId, 0);
        CALL(Font_SetFaceByIndex, stats_font, face);
        uint32_t language = (uint16_t)CALL(Language_Get);
        CALL(Font_SetHeight, stats_font, (7 - (language == 0 ? 1 : 0)) * 2);
        CALL(Font_SetWeight, stats_font, 0x2bc);
        CALL(Font_SetColor, stats_font, self->stats_color);
        defense = CALL(Card_Defense, card) & 0xffff;
        attack = CALL(Card_Attack, card) & 0xffff;
        CALL(String_Format, stats_font, (const char *)STR(0x5eb914, "ATK/%4d DEF/%4d"), attack, defense);
        CALL(TextSprite_Draw, self->text_sprite);
    }

    /* <FONT color="#xxxxxx"><B> */
    Str_Construct(&tail);
    Str_Set(&tail, (const char *)STR(0x5eb90c, "\"><B>"));
    text = (const char *)CALL(Color_FormatHex, self->name_color);
    Str_Construct(&color_text);
    Str_Set(&color_text, text);
    Str_Construct(&font_open);
    Str_Set(&font_open, (const char *)STR(0x5eb8fc, "<FONT color=\"#"));
    length = CALL(String_Concat, &joined_a, &font_open, &color_text);
    length = CALL(String_Concat, &joined_b, length, &tail);
    CALL(String_AssignSub, html, length, 0, String_NoPosition);
    Str_Destroy(&joined_b);
    Str_Destroy(&joined_a);
    Str_Destroy(&font_open);
    Str_Destroy(&color_text);
    Str_Destroy(&tail);

    text = (const char *)CALL(Card_Name, card);
    Str_Append(html, text);
    Str_Append(html, (const char *)STR(0x5eb8ec, "</B></FONT><BR>"));

    if (CALL(Card_IsMonster, card) != 0) {
        /* <FONT color="#xxxxxx">[type] */
        Str_Construct(&tail);
        Str_Set(&tail, (const char *)STR(0x5eb8e8, "\">["));
        text = (const char *)CALL(Color_FormatHex, self->type_color);
        Str_Construct(&color_text);
        Str_Set(&color_text, text);
        Str_Construct(&font_open);
        Str_Set(&font_open, (const char *)STR(0x5eb8fc, "<FONT color=\"#"));
        length = CALL(String_Concat, &joined_a, &font_open, &color_text);
        length = CALL(String_Concat, &joined_b, length, &tail);
        CALL(String_AppendSub, html, length, 0, String_NoPosition);
        Str_Destroy(&joined_b);
        Str_Destroy(&joined_a);
        Str_Destroy(&font_open);
        Str_Destroy(&color_text);
        Str_Destroy(&tail);
        length = CALL(Card_Type, card) & 0xffff;
        text = (const char *)CALL(Card_TypeText, length);
        Str_Append(html, text);
        Str_Append(html, (const char *)STR(0x5eb8d8, "]</FONT><BR>"));
    }

    /* <FONT color="#xxxxxx"> for the description text */
    Str_Construct(&tail);
    Str_Set(&tail, (const char *)ADDR(CardInfo_ColorTagSuffix));
    text = (const char *)CALL(Color_FormatHex, self->text_color);
    Str_Construct(&color_text);
    Str_Set(&color_text, text);
    Str_Construct(&font_open);
    Str_Set(&font_open, (const char *)STR(0x5eb8fc, "<FONT color=\"#"));
    length = CALL(String_Concat, &joined_a, &font_open, &color_text);
    length = CALL(String_Concat, &joined_b, length, &tail);
    CALL(String_AppendSub, html, length, 0, String_NoPosition);
    Str_Destroy(&joined_b);
    Str_Destroy(&joined_a);
    Str_Destroy(&font_open);
    Str_Destroy(&color_text);
    Str_Destroy(&tail);

    text = (const char *)CALL(Card_Text, card);
    Str_Append(html, text);

    length = Text_Length((const char *)STR(0x5eb8c8, "</FONT><HR>"));
    if (!((String_NoPosition - html->length) > length))
        CALL(String_ThrowLengthError);
    if (length != 0) {
        uint32_t new_length = html->length + length;
        if ((uint8_t)CALL(String_Reserve, html, new_length, 0) != 0) {
            char *dst = html->text + html->length;
            const char *rule = (const char *)STR(0x5eb8c8, "</FONT><HR>");
            for (uint32_t i = 0; i < length; i++) dst[i] = rule[i];
            CALL(String_SetLength, html, new_length);
        }
    }

    uint32_t style_text = ADDR(String_Empty);
    if (html->text) style_text = (uint32_t)html->text;
    CALL(TextStyle_SetText, self->style.obj, style_text);
    TextStyle *style = (TextStyle *)self->style.obj;
    style->font = CALL(Language_AdjustId, 1);
    style = (TextStyle *)self->style.obj;
    style->width = self->right - self->left;
    CALL(TextStyle_SetSize, self->style.obj, 0xe);

    TextLayoutRef *layout = &self->text_layout;
    VCALL(layout, 0x04, self->style.obj);
    VCALL(layout, 0x0c);

    VCALL(self, CARDINFO_UPDATE_SCROLL_BAR);
    if (previous_card > 0) {
        Layout *list = CardArt_FullList;
        VCALL(list, 0xc, previous_card);
    }
}
