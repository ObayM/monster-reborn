#include "../types/std.h"

/* constructs a choice dialog and fills it with one button per choice */
GAME_FN(0x43fd20, THISCALL, uint32_t, ChoiceDialog_Construct,
        (void *self, int32_t text_id, int32_t count, int32_t auto_answer))
{
    uint32_t mouse;
    uint32_t mouse_vtbl;
    uint32_t style_holder_vtbl;
    uint32_t call_result;
    uint32_t style_vtbl;
    uint32_t text_width = 0;
    uint32_t text_height = 0;
    int32_t i = 0;

    CALL(Popup_Construct, self);
    FIELD(uint8_t, self, 0x34) = (uint8_t)text_id;
    CALL(String_Tidy, (uint8_t *)self + 0x34, 0);
    CALL(TextStyle_ConstructHolder, (uint8_t *)self + 0x48);
    CALL(Layout_Construct, (uint8_t *)self + 0x5c);
    FIELD(uint32_t, self, 0x00) = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, text_id, 0);
    FIELD(uint32_t, self, 0xe8) = (uint32_t)count;
    FIELD(uint32_t, self, 0xf0) = (uint32_t)auto_answer;
    FIELD(uint8_t, self, 0xf4) = (uint8_t)text_id;
    FIELD(uint32_t, self, 0xf8) = 0;
    FIELD(uint32_t, self, 0xfc) = 0;
    FIELD(uint32_t, self, 0x100) = 0;
    FIELD(uint32_t, self, 0x00) = ADDR(ChoiceDialog_Vtable);

    if ((int32_t)FIELD(uint32_t, self, 0xf0) >= 0) {
        mouse = (uint32_t)Mouse_Object;
        mouse_vtbl = FIELD(uint32_t, (void *)mouse, 0);
        call_result = CALL_THIS(FIELD(uint32_t, (void *)mouse_vtbl, 8), (void *)mouse);
        if ((uint8_t)call_result != 0) {
            CALL(Popup_Close, self, FIELD(uint32_t, self, 0xf0));
            FIELD(uint8_t, self, 0x04) = 0;
            return (uint32_t)self;
        }
    }

    style_holder_vtbl = FIELD(uint32_t, self, 0x48);
    call_result = CALL_THIS(FIELD(uint32_t, (void *)style_holder_vtbl, 8), (uint8_t *)self + 0x48);
    style_vtbl = FIELD(uint32_t, (void *)call_result, 0);
    CALL_THIS(FIELD(uint32_t, (void *)style_vtbl, 0x38), (void *)call_result, &text_width, &text_height);

    if ((int32_t)FIELD(uint32_t, self, 0xe8) > 0) {
        do {
            uint32_t mem = CALL(Mem_Alloc, 0x38);
            uint32_t button;
            uint32_t button_vtbl;
            uint32_t button_vtbl2;
            uint32_t d, t, half, offset, y;
            SharedRef ref;

            if (mem != 0) {
                button = CALL(DialogButton_Construct, (void *)mem, 3, i);
            } else {
                button = 0;
            }

            button_vtbl = FIELD(uint32_t, (void *)button, 0);
            CALL_THIS(FIELD(uint32_t, (void *)button_vtbl, 4), (void *)button,
                      FIELD(uint32_t, self, 0x1c), FIELD(uint32_t, self, 0x20));

            button_vtbl2 = FIELD(uint32_t, (void *)button, 0);
            d = (uint32_t)i - FIELD(uint32_t, self, 0xe8);
            t = (d * 3u) << 3;
            t = t - d;
            half = (uint32_t)((int32_t)FIELD(uint32_t, self, 0x30) / 2);
            offset = t - half;
            y = text_height + offset + 0x0e;
            CALL_THIS(FIELD(uint32_t, (void *)button_vtbl2, 0x0c), (void *)button, 0, y);

            ref.vtbl = ADDR(ButtonRef_Vtable);
            ref.obj = 0;
            ref.next = 0;
            ref.prev = 0;
            CALL_THIS(GAME_VAR(uint32_t, ADDR(ButtonRef_Vtable) + 0x4), &ref);
            if (button != 0) {
                ref.obj = (void *)button;
                ref.next = &ref;
                ref.prev = &ref;
            }
            CALL(Vector_InsertButtonRefs, (uint8_t *)self + 0xf4, FIELD(uint32_t, self, 0xfc), 1, &ref);

            ref.vtbl = ADDR(ButtonRef_Vtable);
            if (ref.next != 0) {
                if (ref.next == &ref) {
                    if (ref.obj != 0) {
                        uint32_t ovt = FIELD(uint32_t, (void *)ref.obj, 0);
                        CALL_THIS(FIELD(uint32_t, (void *)ovt, 0), (void *)ref.obj, 1);
                    }
                } else {
                    ref.next->prev = ref.prev;
                    ref.prev->next = ref.next;
                }
                ref.prev = 0;
                ref.next = 0;
            }
            ref.obj = 0;
            i++;
            ref.vtbl = ADDR(BaseRef_Vtable);
        } while (i < (int32_t)FIELD(uint32_t, self, 0xe8));
    }

    return (uint32_t)self;
}
