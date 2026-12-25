/* Warning with a scrolling text */
#include "../types/asset_list.h"
#include "../types/deck_windows.h"
#include "../types/keys.h"
#include "../pictures.h"
#include "../types/text_layout.h"

/* A warning with a scrolling text. */
GAME_FN(0x474680, THISCALL, uint32_t, WarningWindow_Construct,
        (WarningWindow *self, uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3,
         uint32_t p4, uint32_t x, uint32_t y))
{
    uint32_t *name = STACK_ARGS(uint32_t, 1);   /* a by-value string: p1..p4 */
    uint32_t path[4];                    /* a String handed on by value through four slots */
    uint32_t folder[4], file[4];         /* folder is first used for the text layout the factory builds */
    uint32_t text_height, text_width;
    int32_t width, height;
    uint8_t alloc;

    CALL(Panel_Construct, &self->panel);
    CALL(ScrollBar_ConstructBase, &self->scroll);
    CALL(ImageList_Construct, &self->scroll.pictures);
    CALL(Vector_ConstructWithAlloc, &self->scroll.pictures.name, &alloc);
    self->scroll.pictures.list.vtbl = ADDR(Layout_Vtable);
    self->scroll.control.vtbl = ADDR(WarningScrollBar_Vtable);

    CALL(Array_ConstructEach, &self->ok, sizeof(Button), 1, AT_Button_Construct, AT_Button_Destruct);

    self->text_layout.vtbl = ADDR(TextLayoutRef_BaseVtable);
    CALL(SharedRef_InitTextLayout, &self->text_layout.layout, 0, 0);
    self->text_layout.vtbl = ADDR(TextLayoutRef_Vtable);

    uint8_t *factory = GAME_VAR(uint8_t *, ADDR(TextLayout_Factory));
    uint32_t made = VCALL(factory, 4, folder);
    CALL(SharedRef_Assign, &self->text_layout.layout, made);

    folder[0] = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, folder);
    folder[0] = ADDR(BaseRef_Vtable);

    CALL(Surface_Construct, &self->text);

    self->panel.base.vtbl = ADDR(WarningWindow_Vtable);
    self->panel.mouse = p0;

    uint32_t file_string = CALL(String_Construct, file, STR(0x5ec664, "deck_c/warning.txt"), &p0);
    uint32_t folder_string = CALL(String_Construct, folder, STR(0x5eb5e0, "Mege/y/"), &alloc);
    CALL(String_Concat, path, folder_string, file_string);

    Layout *pictures = &self->panel.pictures;
    VCALL(pictures, ASSETLIST_LOAD_FROM_FILE, path[0], path[1], path[2], path[3]);

    CALL(String_Tidy, folder, 1);
    CALL(String_Tidy, file, 1);

    self->panel.base.layer = 0xbbb;
    uint8_t *surface = (uint8_t *)CALL(ImageList_Get, pictures, 0);
    VCALL(surface, SURFACE_GET_SIZE, &text_width, &text_height);
    VCALL(&self->text, SURFACE_CREATE_CLEARED, text_width, text_height, 0);

    p0 = self->panel.page;   /* p0's slot is the frame index from here on */
    VCALL(pictures->list.ref.obj, 0, &p0);
    VCALL(pictures, ASSETLIST_USE, p0, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[p0] = 0;

    void *frame = ((OwnedPtr *)pictures->list.images.first)[p0].ptr;
    VCALL(frame, SURFACE_GET_SIZE, &width, &height);

    self->panel.x = x - (uint32_t)(width / 2);
    self->panel.y = y - (uint32_t)(height / 2);

    *(uint8_t *)path = (uint8_t)p1;
    CALL(String_Tidy, path, 0);
    CALL(String_AssignSub, path, name, 0, String_NoPosition);
    CALL(WarningWindow_FillText, self, path[0], path[1], path[2], path[3]);

    uint8_t *text = (uint8_t *)name[1];
    self->panel.progress = 0;
    self->panel.state = PANEL_OPENING;

    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }

    return (uint32_t)self;
}

GAME_DELETE(0x474950, WarningWindow_Delete, WarningWindow_Destruct)

/* Frees the layout's string and its images, unlinks the shared game ref, and resets the vtables */
GAME_FN(0x474970, THISCALL, void, WarningScrollBar_Destruct, (Control *self)) {
    uint32_t text = FIELD(uint32_t, self, 0xe4);
    if (text != 0) {
        uint8_t *users = (uint8_t *)(uintptr_t)(text - 1);
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    FIELD(uint32_t, self, 0xe4) = 0;
    FIELD(uint32_t, self, 0xe8) = 0;
    FIELD(uint32_t, self, 0xec) = 0;

    AssetList *assets = &FIELD(AssetList, self, 0x64);
    assets->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), assets, 0x7fffffff);

    Vector *images = &FIELD(Vector, self, 0xc0);
    CALL(OwnVec_Erase, images, (OwnedPtr *)images->first, (OwnedPtr *)images->last);
    CALL(OwnVec_Clear, images);

    CALL(AssetList_Destruct, assets);

    self->vtbl = ADDR(Control_Vtable);
    SharedRef *ref = &self->game;
    ref->vtbl = ADDR(MouseRef_Vtable);
    SharedRef *next = ref->next;
    if (next != NULL) {
        if (next == ref) {
            void *obj = ref->obj;
            if (obj != NULL) {
                uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
                CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x24), obj, 1);
            }
        } else {
            SharedRef *prev = ref->prev;
            next->prev = prev;
            prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}

/* Destructor: releases the text layout reference, the buttons, both picture sets and the control base */
GAME_FN(0x474a90, THISCALL, uint32_t, WarningWindow_Destruct, (WarningWindow *self)) {
    CALL(Surface_Destruct, &self->text);

    /* the text layout reference: unlink it, or drop the object it still owns when it is empty */
    TextLayoutRef *ref = &self->text_layout;
    SharedRef *layout = &ref->layout;
    layout->vtbl = ADDR(SharedRef_TextLayoutVtable);
    if (layout->next != NULL) {
        if (layout->next == layout) {
            if (layout->obj != NULL) {
                uint32_t vtable = *(uint32_t *)layout->obj;
                CALL_THIS(*(uint32_t *)vtable, layout->obj, 1);
            }
        } else {
            layout->next->prev = layout->prev;
            layout->prev->next = layout->next;
        }
        layout->prev = NULL;
        layout->next = NULL;
    }
    layout->obj = NULL;
    layout->vtbl = ADDR(BaseRef_Vtable);
    ref->vtbl = ADDR(TextLayoutRef_BaseVtable);

    CALL(Array_DestructEach, &self->ok, 0xc8, 1, AT_Button_Destruct);

    CALL(String_Tidy, &self->scroll.pictures.name, 1);
    self->scroll.pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &self->scroll.pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->scroll.pictures.list.images);
    CALL(OwnVec_Clear, &self->scroll.pictures.list.images);
    CALL(AssetList_Destruct, &self->scroll.pictures);

    self->scroll.control.vtbl = ADDR(Control_Vtable);
    self->scroll.control.game.vtbl = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, &self->scroll.control.game);
    self->scroll.control.game.vtbl = ADDR(BaseRef_Vtable);

    SharedRef *last = (SharedRef *)self->panel.buttons.last;
    SharedRef *entry = (SharedRef *)self->panel.buttons.first;
    while (entry != last) {
        uint32_t vtable = entry->vtbl;
        CALL_THIS(*(uint32_t *)vtable, entry, 0);
        entry++;
    }

    CALL(Mem_Free, self->panel.buttons.first);
    self->panel.buttons.first = NULL;
    self->panel.buttons.last = NULL;
    self->panel.buttons.end = NULL;

    CALL(String_Tidy, &self->panel.pictures.name, 1);
    self->panel.pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &self->panel.pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->panel.pictures.list.images);
    CALL(OwnVec_Clear, &self->panel.pictures.list.images);
    CALL(AssetList_Destruct, &self->panel.pictures);

    return CALL(ScreenObject_Destruct, self);
}

GAME_DELETE(0x474c80, WarningScrollBar_Delete, WarningScrollBar_Destruct)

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

/* Updates the warning window's buttons and scroll bar, then the panel itself. */
GAME_FN(0x474fc0, THISCALL, uint32_t, WarningWindow_Update, (WarningWindow *self)) {
    uint32_t x = 0;
    uint32_t y = 0;
    CALL(Panel_GetPosition, self, &x, &y);
    self->panel.y = y;
    self->panel.x = x;

    if (self->panel.state == PANEL_OPEN) {
        uint8_t pressed = CALL(Keys_IsPressed, (uint32_t)Game_Instance + 0x410, KEY_CANCEL);
        if (!pressed)
            pressed = VCALL(self->panel.mouse, 0x28);
        if (pressed) {
            if (self->panel.unknown_c8 == 0 && !(uint8_t)VCALL(self, PANEL_IS_ANIMATING)) {
                self->panel.progress = 0;
                self->panel.state = PANEL_CLOSING;
                CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
            }
            CALL(Sound_Play, 0x10000002, 0);
        }

        Button *button = &self->ok;
        for (int32_t i = 0; i < WarningWindow_ButtonCounts[self->panel.page]; i++, button++) {
            int32_t position = FIELD(int32_t, button->pictures.list.names, 4);
            VCALL(button, BUTTON_SET_POS, self->panel.x + position / 1000, self->panel.y + position % 1000);
            VCALL(button, BUTTON_UPDATE);
        }

        int32_t page = self->panel.page;
        int32_t count = WarningWindow_ButtonCounts[page];
        if (count > 0) {
            uint8_t *clicked = &self->ok.clicked;
            for (int32_t i = 0; i < count; i++, clicked += sizeof(Button)) {
                if (*clicked) {
                    FIELD(int32_t, self, 0x2b0 + page * 4) = i;
                    (&self->ok)[i].enabled = 0;
                    self->panel.progress = 0;
                    self->panel.state = PANEL_SWITCHING;
                    CALL(PointerGlide_Start, Pointer_Object, self->panel.return_x, self->panel.return_y);
                    CALL(Sound_Play, 0x10000001, 0);
                    break;
                }
            }
        }
    }

    ScrollBar *scroll = &self->scroll;
    if ((uint8_t)CALL(Keys_IsHeld, Keys_Object, KEY_RIGHT) && scroll->shown) {
        int32_t value = scroll->value + scroll->unknown_60;
        scroll->value = value >= scroll->maximum ? scroll->maximum : value;
    }
    if ((uint8_t)CALL(Keys_IsHeld, Keys_Object, KEY_LEFT) && scroll->shown) {
        int32_t value = scroll->value - scroll->unknown_60;
        scroll->value = value <= scroll->minimum ? scroll->minimum : value;
    }
    if ((uint8_t)CALL(Keys_IsHeld, Keys_Object, KEY_UP) && scroll->shown) {
        int32_t value = scroll->value;
        if (value > scroll->minimum)
            value--;
        scroll->value = value;
    }
    if ((uint8_t)CALL(Keys_IsHeld, Keys_Object, KEY_DOWN) && scroll->shown) {
        int32_t value = scroll->value;
        if (value < scroll->maximum)
            value++;
        scroll->value = value;
    }

    VCALL(scroll, CONTROL_SET_ORIGIN, self->panel.x + 0x11b, self->panel.y + 0x29);
    VCALL(scroll, 0x34);
    return CALL(Panel_Update, self);
}

/* draws the window, then its buttons while it is open */
GAME_FN(0x475280, THISCALL, void, WarningWindow_Draw, (WarningWindow *self, void *target)) {
    const uint32_t *counts = (const uint32_t *)ADDR(WarningWindow_ButtonCounts);

    CALL(Panel_DrawWindow, self, target, &self->text);
    if (self->panel.state != PANEL_OPEN) return;
    if ((int32_t)counts[self->panel.page] <= 0) return;

    Button *button = &self->ok;
    for (int32_t i = 0; i < (int32_t)counts[self->panel.page]; i++) {
        VCALL(button, BUTTON_DRAW, target);
        button++;
    }
}

/* redraws one page of the warning window's text, clipped and shifted by its scroll bar */
GAME_FN(0x4752e0, THISCALL, uint32_t, WarningWindow_DrawContents, (WarningWindow *self, uint8_t *target)) {
    uint32_t page;
    uint32_t rect[4];
    void *ref_obj;
    Layout *pictures;
    uint32_t *page_flags;
    uint32_t *images;
    TextLayoutRef *layout_ref;
    uint8_t *metrics;
    ScrollBar *scroll;
    uint32_t value;
    uint32_t old_bottom;
    uint32_t limit;
    int32_t whole;
    int32_t part;
    int32_t remainder;
    uint32_t layout;

    ref_obj = self->panel.pictures.list.ref.obj;
    page = self->panel.page;
    pictures = &self->panel.pictures;
    VCALL(ref_obj, 0, &page);
    VCALL(pictures, ASSETLIST_USE, page, 0xffffffff);

    page_flags = FIELD(uint32_t *, pictures, 0x28);
    page_flags[page] = 0;
    images = (uint32_t *)self->panel.pictures.list.images.first;
    VCALL(target, SURFACE_DRAW, FIELD(uint32_t, images, page * 8 + 4), 0, 0, 0, 0, 0);

    layout_ref = &self->text_layout;
    metrics = (uint8_t *)VCALL(layout_ref, 8);
    metrics += 0x18;               /* its rectangle */
    rect[0] = FIELD(uint32_t, metrics, 0);
    rect[1] = FIELD(uint32_t, metrics, 4);
    rect[2] = FIELD(uint32_t, metrics, 8);
    rect[3] = FIELD(uint32_t, metrics, 0xc);

    scroll = &self->scroll;
    value = VCALL(scroll, 0x2c);

    old_bottom = rect[3];
    rect[1] = value;
    limit = value + 0x61;
    if ((int32_t)old_bottom >= (int32_t)limit) {
        rect[3] = limit;
    }

    /* the place of the text, x*1000+y in the layout file */
    whole = ((AssetEntry *)self->panel.pictures.list.names)->priority;
    part = whole / 1000;
    remainder = whole % 1000;

    uint32_t vtbl = FIELD(uint32_t, target, 0);   /* read before the layout is asked for */
    layout = VCALL(layout_ref, 8);
    CALL_THIS(FIELD(uint32_t, vtbl, 0x4c), target, layout, (uint32_t)part, (uint32_t)remainder, rect, 0, 0);

    return VCALL(scroll, CONTROL_DRAW, target);
}

/* clamps a counter to 1 and, while it stays below, readies the window to open again */
GAME_FN(0x4753f0, THISCALL, int32_t, WarningWindow_OnClosed, (WarningWindow *self)) {
    int32_t page = self->panel.page + 1;
    if (page >= 1) {
        page = 1;
    }
    self->panel.page = page;
    if (page < 1) {
        self->panel.state = PANEL_OPENING;
        self->panel.progress = 0;
        self->panel.base.active = 0;
        return 0;
    }
    self->panel.base.active = 0;
    return page;
}

/* after the usual update, has the mouse react when a part of the bar was reported */
GAME_FN(0x475430, THISCALL, uint32_t, WarningScrollBar_Update, (ScrollBar *self)) {
    uint32_t result = CALL(ScrollBar_Update, self);
    if (self->reported_part != 0) {
        VCALL(Mouse_Object, 0x18);
    }
    return result;
}
