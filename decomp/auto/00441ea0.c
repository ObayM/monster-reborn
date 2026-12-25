#include "../types/dialogs.h"

/* Tears down TypeDialog's name layout, icons, pictures and text before the Popup base. */
GAME_FN(0x441ea0, THISCALL, uint32_t, TypeDialog_Destruct, (TypeDialog *self)) {
    uint8_t *base = (uint8_t *)self;
    uint8_t *name_layout = base + 0x178;
    uint32_t next;

    FIELD(uint32_t, name_layout, 0) = ADDR(SharedRef_TextLayoutVtable);
    next = FIELD(uint32_t, name_layout, 8);
    if (next != 0) {
        if (next == (uint32_t)(uintptr_t)name_layout) {
            uint32_t obj = FIELD(uint32_t, name_layout, 4);
            if (obj != 0) {
                uint32_t vtbl = FIELD(uint32_t, (void *)(uintptr_t)obj, 0);
                uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0);
                CALL_THIS(fn, (void *)(uintptr_t)obj, 1);
            }
        } else {
            uint32_t previous = FIELD(uint32_t, name_layout, 0xc);
            FIELD(uint32_t, (void *)(uintptr_t)next, 0xc) = previous;
            uint32_t previous_again = FIELD(uint32_t, name_layout, 0xc);
            uint32_t next_again = FIELD(uint32_t, name_layout, 8);
            FIELD(uint32_t, (void *)(uintptr_t)previous_again, 8) = next_again;
        }
        FIELD(uint32_t, name_layout, 0xc) = 0;
        FIELD(uint32_t, name_layout, 8) = 0;
    }
    FIELD(uint32_t, name_layout, 4) = 0;
    FIELD(uint32_t, name_layout, 0) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, base, 0x174) = ADDR(TextLayoutRef_BaseVtable);

    uint8_t *icons = base + 0xe8;
    uint32_t icon_name_text = FIELD(uint32_t, icons, 0x80);
    if (icon_name_text != 0) {
        uint8_t *users = (uint8_t *)(uintptr_t)(icon_name_text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    FIELD(uint32_t, icons, 0x80) = 0;
    FIELD(uint32_t, icons, 0x84) = 0;
    FIELD(uint32_t, icons, 0x88) = 0;
    FIELD(uint32_t, icons, 0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), icons, 0x7fffffff);

    uint8_t *icon_images = icons + 0x5c;
    CALL(OwnVec_DeleteAll, icon_images);
    CALL(OwnVec_Clear, icon_images);
    CALL(AssetList_Destruct, icons);

    uint8_t *pictures = base + 0x5c;
    CALL(String_Tidy, pictures + 0x7c, 1);
    FIELD(uint32_t, pictures, 0) = ADDR(ImageList_Vtable);
    CALL(ImageList_FreeAll, pictures);
    CALL(OwnVec_Clear, pictures + 0x5c);
    CALL(AssetList_Destruct, pictures);

    uint8_t *text_style = base + 0x48;
    FIELD(uint32_t, text_style + 4, 0) = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, text_style + 4);
    FIELD(uint32_t, text_style + 4, 0) = ADDR(BaseRef_Vtable);
    FIELD(uint32_t, text_style, 0) = ADDR(TextLayoutRef_BaseVtable);
    CALL(String_Tidy, base + 0x34, 1);

    FIELD(uint32_t, base, 0) = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, base);
}
