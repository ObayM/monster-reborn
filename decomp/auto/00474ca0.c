#include "../types/deck_windows.h"
#include "../pictures.h"
#include "../types/text_layout.h"

/* Rebuilds the warning's buttons and text, sizes its scroll bar to the text, and moves the pointer to the OK button. */
GAME_FN(0x474ca0, THISCALL, void, WarningWindow_FillText,
        (WarningWindow *self, uint32_t text_alloc, uint32_t text_ptr, uint32_t text_length, uint32_t text_room)) {
    uint32_t text_words[4];
    SharedRef style;
    text_words[0] = text_alloc;
    text_words[1] = text_ptr;
    text_words[2] = text_length;
    text_words[3] = text_room;

    CALL(Vector_EraseRefs, &self->panel.buttons, self->panel.buttons.first, self->panel.buttons.last);

    Button *button = &self->ok;
    for (int32_t i = 0; i < WarningWindow_ButtonCounts[self->panel.page]; i++, button++) {
        uint32_t mouse = CALL(Panel_GetMouse, self);
        CALL(Button_Load, button, WarningWindow_TextPointers[self->panel.page + i], ADDR(InputRef_Vtable), mouse, 0, 0);

        int32_t position = FIELD(int32_t, button->pictures.list.names, 4);
        VCALL(button, BUTTON_SET_POS, self->panel.x + position / 1000, self->panel.y + position % 1000);
        FIELD(uint32_t, button, 0x0c) = 0xbbc;
        button->enabled = 1;
        CALL(Panel_AddButton, self, button);
        button->active = 0;
    }

    ScrollBar *scroll = &self->scroll;
    CALL_THIS(AT_Trunk_BeforeAdd, scroll);
    if (scroll->shown != 1) {
        scroll->shown = 1;
        scroll->unknown_34 = -1;
    }
    VCALL(scroll, CONTROL_SET_ORIGIN, self->panel.x + 0x11b, self->panel.y + 0x29);

    uint32_t length = 0;
    while (*(uint8_t *)(ADDR(WarningWindow_HrTag) + length) != 0)
        length++;
    CALL(String_AppendN, text_words, STR(0x5ebe8c, "<HR>"), length);

    CALL(TextLayout_CreateStyle, &style);

    CALL(TextStyle_SetText, style.obj, String_Text((String *)text_words));

    TextStyle *settings = (TextStyle *)style.obj;
    settings->font = CALL(Language_AdjustId, 0);
    CALL(TextStyle_SetSize, style.obj, 14);
    settings = (TextStyle *)style.obj;
    settings->width = 220;
    settings->line_gap = 0;
    settings->min_line_height = 0;
    settings->bold = 0;
    settings->color = 0x101010;

    VCALL(&self->text_layout, TEXTLAYOUT_SET_STYLE, style.obj);
    VCALL(&self->text_layout, TEXTLAYOUT_ARRANGE_ROWS);
    VCALL(&self->text_layout, TEXTLAYOUT_ADD_TEXT, 0xffffffff);
    Surface *drawn = (Surface *)VCALL(&self->text_layout, 8);
    int32_t top = drawn->clip_top;
    int32_t bottom = drawn->clip_bottom;

    if (bottom - top > 97) {
        scroll->minimum = 0;
        scroll->maximum = bottom - 97;
    } else if (scroll->shown != 0) {
        scroll->shown = 0;
        scroll->unknown_34 = -1;
    }

    int32_t width, height;
    uint32_t picture = CALL(ImageList_Get, &self->ok.pictures, 0);
    VCALL(picture, SURFACE_GET_SIZE, &width, &height);
    CALL(PointerGlide_Start, Pointer_Object, self->ok.x + width / 2, self->ok.y + height / 2);

    style.vtbl = ADDR(TextLayoutRef_BaseVtable) + 0x28;
    SharedRef *next = style.next;
    if (next) {
        if (next == &style) {
            if (style.obj)
                VCALL(style.obj, 0, 1);
        } else {
            SharedRef *prev = style.prev;
            next->prev = prev;
            prev->next = next;
        }
        style.prev = NULL;
        style.next = NULL;
    }

    char *released = ((String *)text_words)->text;
    style.obj = NULL;
    style.vtbl = ADDR(BaseRef_Vtable);

    if (released) {
        uint8_t users = released[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, released - 1);
        else
            released[-1] = users - 1;
    }
}
