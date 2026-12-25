#include "../pictures.h"

typedef struct TempRef {
    uint32_t vtbl;
    uint32_t obj;
    uint32_t next;
    uint32_t prev;
} TempRef;

/* Rebuilds the warning's buttons and text, sizes its scroll bar to the text, and moves the pointer to the OK button. */
GAME_FN(0x474ca0, THISCALL, void, WarningWindow_FillText, (uint32_t self, uint32_t text_alloc, uint32_t text_ptr, uint32_t text_length, uint32_t text_room)) {
    uint32_t text_words[4];
    TempRef style_ref;
    int32_t button_count;
    int32_t i;
    uint32_t object_address;
    uint32_t scroll;
    uint32_t vtbl;
    uint32_t method;
    uint32_t button_name;
    uint32_t mouse;
    uint32_t names;
    int32_t packed_position;
    int32_t position_x_part;
    int32_t position_y_part;
    uint32_t button_y;
    uint32_t button_x;
    uint32_t suffix_length;
    uint32_t temp;
    uint32_t style_object;
    int32_t language_id;
    uint32_t picture;
    uint32_t picture_width;
    uint32_t picture_height;
    int32_t half_width;
    int32_t half_height;
    uint32_t pointer_x;
    uint32_t pointer_y;
    uint32_t rect_left;
    uint32_t rect_top;
    uint32_t rect_right;
    uint32_t rect_bottom;
    int32_t text_height;
    uint32_t next_ref;
    uint32_t prev_ref;
    uint32_t text_to_release;

    text_words[0] = text_alloc;
    text_words[1] = text_ptr;
    text_words[2] = text_length;
    text_words[3] = text_room;

    CALL(Vector_EraseRefs, self + 0xdc,
         *(uint32_t *)(self + 0xe0),
         *(uint32_t *)(self + 0xe4));

    button_count = *(int32_t *)(ADDR(WarningWindow_ButtonCounts) +
                                (uint32_t)*(int32_t *)(self + 0xbc) * 4);
    if (button_count > 0) {
        i = 0;
        object_address = self + 0x1e8;
        do {
            mouse = CALL(Panel_GetMouse, self);
            button_name = *(uint32_t *)(ADDR(WarningWindow_TextPointers) +
                          ((uint32_t)*(int32_t *)(self + 0xbc) + (uint32_t)i) * 4);
            CALL(Button_Load, object_address, button_name, ADDR(InputRef_Vtable), mouse, 0, 0);

            names = *(uint32_t *)(object_address + 0x18);
            packed_position = *(int32_t *)(names + 4);
            position_x_part = packed_position / 1000;
            position_y_part = packed_position % 1000;

            button_y = *(uint32_t *)(self + 0xa4) + (uint32_t)position_y_part;
            button_x = *(uint32_t *)(self + 0xa0) + (uint32_t)position_x_part;

            vtbl = *(uint32_t *)object_address;
            method = *(uint32_t *)(vtbl + 0x10);
            CALL_THIS(method, object_address, button_x, button_y);

            *(uint32_t *)(object_address + 0x0c) = 0xbbc;
            *(uint8_t *)(object_address + 0xc3) = 1;
            CALL(Panel_AddButton, self, object_address);

            *(uint8_t *)(object_address + 0x04) = 0;
            i++;
            object_address += 0xc8;
            button_count = *(int32_t *)(ADDR(WarningWindow_ButtonCounts) +
                                        (uint32_t)*(int32_t *)(self + 0xbc) * 4);
        } while (i < button_count);
    }

    scroll = self + 0xf0;
    CALL_THIS(AT_Trunk_BeforeAdd, scroll);

    if (*(uint8_t *)(scroll + 0x3c) != 1) {
        *(uint8_t *)(scroll + 0x3c) = 1;
        *(uint32_t *)(scroll + 0x34) = 0xffffffff;
    }

    vtbl = *(uint32_t *)scroll;
    method = *(uint32_t *)(vtbl + 4);
    CALL_THIS(method, scroll,
              *(uint32_t *)(self + 0xa0) + 0x11b,
              *(uint32_t *)(self + 0xa4) + 0x29);

    suffix_length = 0;
    while (*(uint8_t *)(ADDR(WarningWindow_HrTag) + suffix_length) != 0) {
        suffix_length++;
    }
    CALL(String_AppendN, (uint32_t)text_words, STR(0x5ebe8c, "<HR>"), suffix_length);

    CALL(TextLayout_CreateStyle, (uint32_t)&style_ref);

    temp = text_words[1];
    if (temp == 0) {
        temp = ADDR(String_Empty);
    }
    CALL(TextStyle_SetText, style_ref.obj, temp);

    style_object = style_ref.obj;
    language_id = (int32_t)CALL(Language_AdjustId, 0);
    *(uint32_t *)(style_object + 0x1c) = (uint32_t)language_id;

    CALL(TextStyle_SetSize, style_ref.obj, 0x0e);

    temp = style_ref.obj;
    *(uint32_t *)(temp + 0x04) = 0xdc;
    *(uint32_t *)(temp + 0x08) = 0;
    *(uint32_t *)(temp + 0x0c) = 0;
    *(uint8_t *)(temp + 0x58) = 0;
    *(uint32_t *)(temp + 0x24) = 0x101010;

    object_address = self + 0x2b4;

    vtbl = *(uint32_t *)object_address;
    method = *(uint32_t *)(vtbl + 4);
    CALL_THIS(method, object_address, style_ref.obj);

    vtbl = *(uint32_t *)object_address;
    method = *(uint32_t *)(vtbl + 0x0c);
    CALL_THIS(method, object_address);

    vtbl = *(uint32_t *)object_address;
    method = *(uint32_t *)(vtbl + 0x10);
    CALL_THIS(method, object_address, 0xffffffff);

    vtbl = *(uint32_t *)object_address;
    method = *(uint32_t *)(vtbl + 0x08);
    temp = CALL_THIS(method, object_address);

    temp += 0x18;
    rect_left = *(uint32_t *)temp;
    rect_top = *(uint32_t *)(temp + 0x04);
    rect_right = *(uint32_t *)(temp + 0x08);
    rect_bottom = *(uint32_t *)(temp + 0x0c);
    (void)rect_left;
    (void)rect_right;

    text_height = (int32_t)(rect_bottom - rect_top);
    if (text_height > 0x61) {
        *(uint32_t *)(scroll + 0x58) = 0;
        *(uint32_t *)(scroll + 0x5c) = rect_bottom - 0x61;
    } else if (*(uint8_t *)(scroll + 0x3c) != 0) {
        *(uint8_t *)(scroll + 0x3c) = 0;
        *(uint32_t *)(scroll + 0x34) = 0xffffffff;
    }

    picture = CALL(ImageList_Get, self + 0x1f8, 0);
    vtbl = *(uint32_t *)picture;
    method = *(uint32_t *)(vtbl + 0x38);
    CALL_THIS(method, picture, (uint32_t)&picture_width, (uint32_t)&picture_height);

    half_width = (int32_t)picture_width / 2;
    half_height = (int32_t)picture_height / 2;
    pointer_x = *(uint32_t *)(self + 0x294) + (uint32_t)half_width;
    pointer_y = *(uint32_t *)(self + 0x29c) + (uint32_t)half_height;

    CALL(PointerGlide_Start, Pointer_Object, pointer_x, pointer_y);

    style_ref.vtbl = ADDR(TextLayoutRef_BaseVtable) + 0x28;
    next_ref = style_ref.next;
    if (next_ref != 0) {
        if (next_ref == (uint32_t)&style_ref) {
            style_object = style_ref.obj;
            if (style_object != 0) {
                vtbl = *(uint32_t *)style_object;
                method = *(uint32_t *)vtbl;
                CALL_THIS(method, style_object, 1);
            }
        } else {
            prev_ref = style_ref.prev;
            *(uint32_t *)(next_ref + 0x0c) = prev_ref;
            *(uint32_t *)(prev_ref + 0x08) = next_ref;
        }
        style_ref.prev = 0;
        style_ref.next = 0;
    }

    text_to_release = text_words[1];
    style_ref.obj = 0;
    style_ref.vtbl = ADDR(BaseRef_Vtable);

    if (text_to_release != 0) {
        uint8_t users = *(uint8_t *)(text_to_release - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text_to_release - 1);
        } else {
            *(uint8_t *)(text_to_release - 1) = (uint8_t)(users - 1);
        }
    }
}
