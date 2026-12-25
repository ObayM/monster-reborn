/* The panel that describes a card */
#include "../types/card_info.h"
#include "../types/font.h"
#include "../pictures.h"
#include "../pixels.h"
#include "../types/text_layout.h"

GAME_EMPTY_INIT(0x41a7d0, CardInfo_StaticInit)

/* initialises the card-list controller and its global loaders and subobjects */
GAME_FN(0x41a800, THISCALL, uint32_t, CardInfo_Construct, (CardInfo *self))
{
    uint8_t empty_alloc = ORIG_STACK(uint8_t, 0x13);

    CALL(ScreenObject_Construct, self, 1);
    self->shown_card = -1;
    self->card = 0;
    self->art_user_vtbl = ADDR(CardArt_Vtable);

    if (CardArt_Users++ == 0) {
        uint32_t full = CALL(Mem_Alloc, 0x8c);
        CardArt_FullList = (Layout *)(full ? CALL(Layout_Construct, full) : 0);

        uint32_t mini = CALL(Mem_Alloc, 0x8c);
        CardArt_MiniList = (Layout *)(mini ? CALL(Layout_Construct, mini) : 0);

        /* the load functions take a std::string by value, so its four words go on as arguments */
        uint32_t full_name[4];
        *(uint8_t *)full_name = empty_alloc;
        CALL(String_Tidy, full_name, 0);
        CALL(String_AssignN, full_name, STR(0x5eb89c, "Mege/card/list_card.txt"),
             __builtin_strlen((char *)STR(0x5eb89c, "Mege/card/list_card.txt")));

        VCALL(CardArt_FullList, 0, full_name[0], full_name[1], full_name[2], full_name[3]);

        uint32_t mini_name[4];
        CALL(String_Construct, mini_name, STR(0x5eb884, "Mege/mini/list_card.txt"), &empty_alloc);
        VCALL(CardArt_MiniList, 0, mini_name[0], mini_name[1], mini_name[2], mini_name[3]);

        uint32_t picture = CALL(ImageList_Get, CardArt_FullList, 0);
        VCALL(picture, IMAGELIST_RESET, ADDR(CardArt_FullWidth), ADDR(CardArt_FullHeight));

        picture = CALL(ImageList_Get, CardArt_MiniList, 0);
        VCALL(picture, IMAGELIST_RESET, ADDR(CardArt_MiniWidth), ADDR(CardArt_MiniHeight));
    }

    CALL(ImageList_Construct, &self->pictures.list);
    self->pictures.name.alloc = empty_alloc;
    CALL(String_Tidy, &self->pictures.name, 0);
    self->pictures.list.vtbl = ADDR(Layout_Vtable);

    self->html.alloc = empty_alloc;
    CALL(String_Tidy, &self->html, 0);

    SharedRef *style = &self->style;
    style->obj = 0;
    style->vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    style->prev = 0;
    style->next = 0;

    self->text_layout.vtbl = ADDR(TextLayoutRef_BaseVtable);
    CALL(SharedRef_InitTextLayout, &self->text_layout.layout, 0, 0);
    self->text_layout.vtbl = ADDR(TextLayoutRef_Vtable);

    SharedRef local_ref;
    uint32_t new_layout = VCALL(TextLayout_Factory, 4, &local_ref);
    CALL(SharedRef_Assign, &self->text_layout.layout, new_layout);
    CALL(SharedRef_DestructTextLayout, &local_ref);
    CALL(TextSprite_Init, self->text_sprite);

    self->vtbl = ADDR(CardInfo_Vtable);
    self->layer = 0xffffff00;

    SharedRef *new_style = (SharedRef *)CALL(TextLayout_CreateStyle, (uint32_t)&local_ref);
    if (style != new_style) {
        CALL_THIS(FIELD(uint32_t, style->vtbl, 4), style);
        if (new_style->next != 0) {
            /* let go of the old style and hang style on the new one's ring of users */
            style->next = new_style;
            style->prev = new_style->prev;
            new_style->prev->next = style;
            new_style->prev = style;
        }
        style->obj = new_style->obj;
    }

    local_ref.vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    CALL(SharedRef_Release, &local_ref);
    CALL(ImageList_LoadGameFile, &self->pictures.list, STR(0x5eb8b4, "duel/card/icon.txt"));

    self->name_color = 0xffff;
    self->stats_color = 0xffff;
    self->unknown_1b8 = 0xe;
    self->type_color = 0xff00;
    self->text_color = 0xffffff;

    return (uint32_t)self;
}

/* stores the asked-for card into the info panel */
GAME_FN(0x41b050, THISCALL, void, CardInfo_SetCard, (CardInfo *self, uint32_t card)) {
    self->card = card;
}

GAME_DELETE(0x41b060, CardInfo_Delete, CardInfo_Destruct)

/* destructor body of the card detail panel: drops the text sprite, the text layout, the style, the html text and the pictures */
GAME_FN(0x41b080, THISCALL, uint32_t, CardInfo_Destruct, (CardInfo *self)) {
    self->vtbl = ADDR(CardInfo_Vtable);
    uint8_t *sprite = self->text_sprite;
    FIELD(uint32_t, sprite, 0) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);
    CALL(Font_Destruct, sprite + 0x80);
    CALL(Surface_Destruct, sprite);

    TextLayoutRef *ref = &self->text_layout;
    ref->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &ref->layout);
    ref->layout.vtbl = ADDR(BaseRef_Vtable);
    ref->vtbl = ADDR(TextLayoutRef_BaseVtable);

    /* lets go of the style's shared text layout object */
    SharedRef *style = &self->style;
    style->vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    uint32_t next = (uint32_t)style->next;
    if (next != 0) {
        if (next == (uint32_t)style) {
            uint32_t obj = (uint32_t)style->obj;
            if (obj != 0) {
                VCALL(obj, 0, 1);
            }
        } else {
            style->next->prev = style->prev;
            style->prev->next = style->next;
        }
        style->prev = NULL;
        style->next = NULL;
    }
    style->obj = NULL;
    style->vtbl = ADDR(BaseRef_Vtable);

    /* lets go of the html text, then empties the string */
    uint32_t text = (uint32_t)self->html.text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    self->html.text = NULL;
    self->html.length = 0;
    self->html.room = 0;

    CALL(String_Tidy, &self->pictures.name, 1);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures);

    self->art_user_vtbl = ADDR(CardArt_Vtable);
    CardArt_Users--;
    if (CardArt_Users == 0) {
        if (CardArt_FullList != NULL) {
            VCALL(CardArt_FullList, IMAGELIST_DELETE, 1);
            CardArt_FullList = NULL;
        }
        if (CardArt_MiniList != NULL) {
            VCALL(CardArt_MiniList, IMAGELIST_DELETE, 1);
            CardArt_MiniList = NULL;
        }
    }

    return CALL(ScreenObject_Destruct, self);
}

/* per-frame scroll/selection adjust: moves the value at +0x54 within [+0x58, +0x5c] based on input */
static void ScrollStepUp(DetailScrollBar *scroll) {
    int32_t value = scroll->value - scroll->step;
    if (value < scroll->minimum) value = scroll->minimum;
    scroll->value = value;
}

static void ScrollStepDown(DetailScrollBar *scroll) {
    int32_t value = scroll->step + scroll->value;
    if (value > scroll->maximum) value = scroll->maximum;
    scroll->value = value;
}

GAME_FN(0x41b250, THISCALL, uint32_t, CardInfo_Scroll, (CardInfo *self)) {
    VCALL(self->scroll, 0x34);

    int32_t wheel = (int32_t)VCALL(Mouse_Object, 0x44);
    if (wheel > 0) {
        if (self->scroll->shown) ScrollStepUp(self->scroll);
    } else if (wheel < 0) {
        if (self->scroll->shown) ScrollStepDown(self->scroll);
    }

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, 0x17) != 0) {
        DetailScrollBar *scroll = self->scroll;
        if (!scroll->shown) return (uint32_t)(uintptr_t)scroll;
        ScrollStepUp(scroll);
        return (uint32_t)(uintptr_t)scroll;
    }

    uint32_t pressed = CALL(Keys_IsPressed, Keys_Object, 0x18);
    if ((uint8_t)pressed == 0) return pressed;
    DetailScrollBar *scroll = self->scroll;
    if (!scroll->shown) return (uint32_t)(uintptr_t)scroll;
    ScrollStepDown(scroll);
    return (uint32_t)(uintptr_t)scroll;
}

/* has the text layout measure itself and shows the scroll bar when the text is taller than the panel */
GAME_FN(0x41b320, THISCALL, void, CardInfo_UpdateScrollBar, (CardInfo *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *height = (int32_t *)(frame + 8);
    uint32_t *width = (uint32_t *)(frame + 0xc);

    void *layout = (void *)VCALL(&self->text_layout, 8);
    VCALL(layout, 0x38, width, height);

    int32_t room = self->bottom - self->top;
    if (CALL(Card_IsMonster, (uint16_t)self->shown_card) != 0)
        room -= self->unknown_1b8 + 1;

    int32_t needed = *height;
    if (needed > room) {
        DetailScrollBar *scroll = self->scroll;
        if (scroll->shown != 1) {
            scroll->shown = 1;
            scroll->drag_grab = -1;
        }
        scroll->minimum = 0;
        scroll->maximum = needed - room;
        scroll->drag_grab = -1;
        self->scroll->value = 0;
    } else {
        DetailScrollBar *scroll = self->scroll;
        if (scroll->shown != 0) {
            scroll->shown = 0;
            scroll->drag_grab = -1;
        }
    }
}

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

/* The color as hex text with red and blue swapped, for HTML. */
GAME_FN(0x41bb00, CDECLCALL, uint32_t, Color_FormatHex, (uint32_t color)) {
    uint32_t rgb = (((color & 0xff) << 8) | ((color >> 8) & 0xff)) << 8;
    rgb |= (color >> 16) & 0xff;
    WIN32_CDECL(wsprintfA, ADDR(Color_HexText), STR(0x5eb924, "%x"), rgb);
    return ADDR(Color_HexText);
}

/* draws the scroll bar and the framed panel rows, and over them the attribute and type icons and the card text when a card is shown */
GAME_FN(0x41bb40, THISCALL, uint32_t, CardInfo_Draw, (CardInfo *self, Surface *surface)) {
    uint32_t scratch[8];
    uint32_t index;
    uint32_t result;
    uint8_t *text_sprite;
    ImageList *list;
    Surface *icon;
    void *holder;
    void *layout;
    void *picture;
    TextLayoutRef *text_layout;
    uint32_t icon_index, value, icon_y, height, cell_width, kind;

    VCALL(self->scroll, CONTROL_DRAW, surface);

    kind = (uint16_t)self->shown_card;
    if (CALL(Card_IsMonster, kind) != 0) {
        text_sprite = self->text_sprite;
        VCALL(text_sprite, 0x38, &scratch[1], &scratch[3]);
        VCALL(self, CARDINFO_DRAW_FRAME_ROW, surface, self->bottom - self->unknown_1b8 - 1);
        value = (uint16_t)CALL(Language_Get);
        icon_y = (uint32_t)(value == 0) - self->unknown_1b8 + self->bottom;
        VCALL(surface, SURFACE_COPY_KEYED, text_sprite, self->right - scratch[1], icon_y, 0, 0, 0);

        /* the attribute icon, one cell of the strip the first layout entry names */
        kind = (uint16_t)self->shown_card;
        icon_index = CALL(Card_Attribute, kind) & 0xffff;
        list = &self->pictures.list;
        index = 0;
        VCALL(self->pictures.list.ref.obj, 0, &index);
        VCALL(list, 8, index, 0xffffffff);
        FIELD(uint32_t *, list, 0x28)[index] = 0;
        icon = (Surface *)((OwnedPtr *)list->images.first)[index].ptr;
        VCALL(icon, 0x38, &scratch[0], &scratch[2]);
        cell_width = (uint32_t)((int32_t)scratch[0] / *(int32_t *)(self->pictures.list.names + 4));
        scratch[5] = 0;
        scratch[4] = (icon_index - 1) * cell_width;
        scratch[0] = cell_width;
        scratch[6] = icon_index * cell_width;
        scratch[7] = scratch[2];
        index = 0;
        holder = list->ref.obj;
        VCALL(holder, 0, &index);
        VCALL(list, 8, index, 0xffffffff);
        FIELD(uint32_t *, list, 0x28)[index] = 0;
        icon = (Surface *)((OwnedPtr *)list->images.first)[index].ptr;
        VCALL(surface, 0x4c, icon, self->left - 1, self->bottom - self->unknown_1b8, &scratch[4], 0, 0);

        /* the type icon, one cell of the strip the second layout entry names */
        kind = (uint16_t)self->shown_card;
        icon_index = CALL(Card_Type, kind) & 0xffff;
        index = 1;
        holder = list->ref.obj;
        VCALL(holder, 0, &index);
        VCALL(list, 8, index, 0xffffffff);
        FIELD(uint32_t *, list, 0x28)[index] = 0;
        icon = (Surface *)((OwnedPtr *)list->images.first)[index].ptr;
        VCALL(icon, 0x38, &scratch[0], &scratch[2]);
        cell_width = (uint32_t)((int32_t)scratch[0] / *(int32_t *)(self->pictures.list.names + 0xc));
        scratch[5] = 0;
        scratch[4] = (icon_index - 1) * cell_width;
        scratch[0] = cell_width;
        scratch[6] = icon_index * cell_width;
        scratch[7] = scratch[2];
        index = 1;
        holder = list->ref.obj;
        VCALL(holder, 0, &index);
        VCALL(list, 8, index, 0xffffffff);
        FIELD(uint32_t *, list, 0x28)[index] = 0;
        icon = (Surface *)((OwnedPtr *)list->images.first)[index].ptr;
        VCALL(surface, 0x4c, icon, self->left + 0xf, self->bottom - self->unknown_1b8, &scratch[4], 0, 0);
    }

    result = self->shown_card;
    if (result != 0) {
        text_layout = &self->text_layout;
        layout = (void *)VCALL(text_layout, 8);
        VCALL(layout, 0x38, &scratch[3], &index);
        kind = (uint16_t)self->shown_card;
        height = self->bottom - self->top;
        if (CALL(Card_IsMonster, kind) != 0) {
            height += 0xffffffffu - self->unknown_1b8;
        }
        scratch[5] = self->top;
        scratch[4] = 0;
        scratch[6] = 0x320;
        scratch[7] = self->top + height;
        holder = self->scroll;
        value = VCALL(holder, 0x2c);
        picture = (void *)VCALL(text_layout, 8);
        result = VCALL(surface, 0x4c, picture, self->left, self->top - value, 0, 0, &scratch[4]);
    }
    return result;
}

/* refreshes the panel, runs the step at slot 0x1c, then draws the text */
GAME_FN(0x46f7a0, THISCALL, uint32_t, CardInfo_DrawParts, (CardInfo *self, uint32_t arg)) {
    VCALL(self, CARDINFO_REFRESH);
    VCALL(self, 0x1c, arg);
    return VCALL(self, CARDINFO_DRAW_TEXT, arg);
}
