#include "../types/dialogs.h"
#include "../types/keys.h"
#include "../types/text_layout.h"

/* the style object behind a shared reference; read again after every call that may have replaced it */
static inline TextStyle *Shared_Style(SharedRef *ref) {
    return (TextStyle *)(uintptr_t)*(volatile uint32_t *)&ref->obj;
}

/* Moves the highlighted monster type with the left and right keys, and shows the name of the type it is on */
GAME_FN(0x442220, THISCALL, void, TypeDialog_Update, (TypeDialog *self)) {
    uint32_t dialog = (uint32_t)(uintptr_t)self;

    CALL(Dialog_Update, dialog);

    if (self->dialog.popup.done) {
        self->chosen_time = self->chosen_time + 1;
        return;
    }

    if (self->dialog.popup.fade == 0) {
        int pressed = 0;
        if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT)) {
            pressed = 1;
        } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT)) {
            pressed = 1;
        }
        if (pressed) {
            uint32_t index, cell[2];
            if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT)) {
                int32_t selected = self->selected;
                if (selected < 1) index = 0x13;
                else index = selected - 1;
            } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT)) {
                int32_t selected = self->selected;
                if (selected < 0x13) index = selected + 1;
                else index = 0;
            } else {
                index = cell[0];   /* one of the two keys was down a moment ago, so this is not reached */
            }
            uint32_t *pos = (uint32_t *)(uintptr_t)CALL(TypeDialog_GetCellPos, dialog, cell, index);
            uint32_t x = *pos + 0x10;
            uint32_t y = pos[1] + 0x10;
            CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, 0, x, y);
            CALL(Sound_PlayMenu, 0);
        }
    }

    int32_t selected = self->selected;
    if (selected >= 0 && selected != self->shown) {
        SharedRef ref;
        CALL(TextLayout_CreateStyle, &ref);

        uint32_t type_index = self->selected + 1;
        TextStyle *style = Shared_Style(&ref);
        uint32_t type_text = CALL(Card_TypeText, type_index);
        CALL(TextStyle_SetText, style, type_text);

        style = Shared_Style(&ref);
        style->font = CALL(Language_AdjustId, 1);

        style = Shared_Style(&ref);
        style->bold = 1;

        style = Shared_Style(&ref);
        CALL(TextStyle_SetSize, style, 0x12);

        style = Shared_Style(&ref);
        style->color = 0x80ff80;

        style = Shared_Style(&ref);
        style->width = self->dialog.popup.width;

        uint8_t *name_style = self->name_style;
        style = Shared_Style(&ref);
        VCALL(name_style, TEXTLAYOUT_SET_STYLE, style);
        VCALL(name_style, TEXTLAYOUT_ARRANGE_ROWS);
        VCALL(name_style, TEXTLAYOUT_ADD_TEXT, -1);

        /* let go of the style; when this was the last share, the object deletes itself and we are done */
        ref.vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
        SharedRef *next = ref.next;
        if (next != NULL) {
            if (next == &ref) {
                void *obj = ref.obj;
                if (obj != NULL) {
                    VCALL(obj, 0, 1);
                    return;
                }
            } else {
                SharedRef *prev = ref.prev;
                next->prev = prev;
                prev->next = next;
            }
        }
    }
}
