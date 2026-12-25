#include "../decomp.h"

/* constructor for a game object (vtable progression Popup_Vtable -> Dialog_Vtable -> YesNoDialog_Vtable) */
GAME_FN(0x43f740, THISCALL, uint32_t, YesNoDialog_Construct, (void *self, uint32_t text_id))
{
    CALL(ScreenObject_Construct, self, 1);
    FIELD(uint32_t, self, 0x00) = ADDR(Popup_Vtable);
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x18) = 0;
    FIELD(uint8_t, self, 0x19) = 0;
    FIELD(uint32_t, self, 0x0c) = 0x700;
    FIELD(uint32_t, self, 0x14) = 0x100;
    FIELD(uint8_t, self, 0x34) = (uint8_t)text_id;
    CALL(String_Tidy, (uint8_t *)self + 0x34, 0);
    CALL(TextStyle_ConstructHolder, (uint8_t *)self + 0x48);
    CALL(Layout_Construct, (uint8_t *)self + 0x5c);
    FIELD(uint32_t, self, 0x00) = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, text_id, 2);
    CALL(DialogButton_Construct, (uint8_t *)self + 0xe8, 1, 0);
    CALL(DialogButton_Construct, (uint8_t *)self + 0x120, 2, 0);
    FIELD(uint32_t, self, 0x00) = ADDR(YesNoDialog_Vtable);

    {
        uint32_t origin_x = FIELD(uint32_t, self, 0x1c);
        uint32_t origin_y = FIELD(uint32_t, self, 0x20);
        uint8_t *vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, (uint8_t *)self + 0xe8, 0);
        CALL_THIS(FIELD(uint32_t, vt, 4), (uint8_t *)self + 0xe8, origin_x, origin_y);
    }
    {
        uint32_t origin_x = FIELD(uint32_t, self, 0x1c);
        uint32_t origin_y = FIELD(uint32_t, self, 0x20);
        uint8_t *vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, (uint8_t *)self + 0x120, 0);
        CALL_THIS(FIELD(uint32_t, vt, 4), (uint8_t *)self + 0x120, origin_x, origin_y);
    }
    {
        int32_t height = (int32_t)FIELD(uint32_t, self, 0x30);
        uint8_t *vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, (uint8_t *)self + 0xe8, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0xc), (uint8_t *)self + 0xe8, 0, (uint32_t)(height / 2));
    }
    {
        int32_t height = (int32_t)FIELD(uint32_t, self, 0x30);
        uint8_t *vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, (uint8_t *)self + 0x120, 0);
        CALL_THIS(FIELD(uint32_t, vt, 0xc), (uint8_t *)self + 0x120, 0, (uint32_t)(height / 2));
    }
    {
        uint8_t *mouse = (uint8_t *)(uintptr_t)(uint32_t)Mouse_Object;
        uint8_t *vt = (uint8_t *)(uintptr_t)FIELD(uint32_t, mouse, 0);
        uint8_t pressed = (uint8_t)CALL_THIS(FIELD(uint32_t, vt, 8), mouse);
        if (pressed != 0) {
            CALL(Popup_Close, self, 0);
            FIELD(uint8_t, self, 0x04) = 0;
        }
    }
    return (uint32_t)(uintptr_t)self;
}
