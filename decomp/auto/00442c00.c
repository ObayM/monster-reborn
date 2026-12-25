#include "../types/dialogs.h"
#include "../types/keys.h"
#include "../types/text_layout.h"

/* moves the attribute selection with the arrow keys and redraws the name of the chosen attribute */
GAME_FN(0x442c00, THISCALL, void, AttributeDialog_Update, (AttributeDialog *self)) {
    CALL(Dialog_Update, self);

    if (self->picked != 0) {
        self->chosen_time += 1;
    }

    if (self->dialog.popup.done) {
        return;
    }

    if (self->dialog.popup.fade == 0) {
        int moved;

        moved = (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) != 0;
        if (!moved) {
            moved = (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) != 0;
        }

        if (moved) {
            uint32_t slot_pos[2];
            uint32_t new_current;
            uint32_t *slot;
            uint32_t x;
            uint32_t y;

            if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) != 0) {
                if (self->current < 1) {
                    new_current = 5;
                } else {
                    new_current = (uint32_t)self->current - 1u;
                }
            } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) != 0) {
                if (self->current < 5) {
                    new_current = (uint32_t)self->current + 1u;
                } else {
                    new_current = 0;
                }
            } else {
                new_current = slot_pos[0];   /* both keys came up again between the checks */
            }

            slot = (uint32_t *)CALL(AttributeDialog_GetSlotPos, self, slot_pos, new_current);
            x = *slot + 0x10u;
            y = slot[1] + 0x10u;

            CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, 0, x, y);
            CALL(Sound_PlayMenu, 0);
        }
    }

    if (self->current >= 0 && self->current != self->shown) {
        volatile uint32_t style[4];   /* a list node: vtable, object, next, prev */
        TextStyle *text_style;
        uint32_t text_id;
        uint32_t attribute_text;
        uint8_t *name_style;
        uint32_t vtbl;
        uint32_t arg;
        uint32_t obj;
        uint32_t next;
        uint32_t prev;

        CALL(TextLayout_CreateStyle, (uint32_t)(uintptr_t)style);

        text_style = (TextStyle *)style[1];
        text_id = (uint32_t)self->current + 1u;
        attribute_text = CALL(Card_AttributeText, text_id);
        CALL(TextStyle_SetText, text_style, attribute_text);

        text_style = (TextStyle *)style[1];
        text_style->font = CALL(Language_AdjustId, 1);

        text_style = (TextStyle *)style[1];
        text_style->bold = 1;

        text_style = (TextStyle *)style[1];
        CALL(TextStyle_SetSize, text_style, 0x12);

        text_style = (TextStyle *)style[1];
        text_style->color = 0x80ff80;

        text_style = (TextStyle *)style[1];
        text_style->width = self->dialog.popup.width;

        name_style = self->name_style;

        vtbl = *(uint32_t *)name_style;
        arg = style[1];
        CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[1], name_style, arg);

        vtbl = *(uint32_t *)name_style;
        CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[3], name_style);

        vtbl = *(uint32_t *)name_style;
        CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[4], name_style, 0xffffffff);

        style[0] = ADDR(TextLayoutRef_BaseVtable) + 0x28;
        next = style[2];

        if (next != 0) {
            if (next == (uint32_t)(uintptr_t)&style[0]) {
                obj = style[1];
                if (obj != 0) {
                    vtbl = *(uint32_t *)(uintptr_t)obj;
                    CALL_THIS(((uint32_t *)(uintptr_t)vtbl)[0], obj, 1);
                }
            } else {
                prev = style[3];
                *(uint32_t *)(next + 0x0c) = prev;

                prev = style[3];
                next = style[2];
                *(uint32_t *)(prev + 0x08) = next;
            }
        }
    }
}
