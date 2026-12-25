#include "../types/image_list.h"

/* destructor: releases the shared number font, the pictures' file name and the loaded pictures, then the base classes */
GAME_FN(0x413f50, THISCALL, uint32_t, AttackDisplay_Destruct, (uint8_t *self)) {
    *(uint32_t *)(self + 0xc4) = ADDR(NumberFont_Vtable);

    uint32_t font_users = NumberFont_Users - 1;
    NumberFont_Users = font_users;
    if (font_users == 0) {
        Layout *font = NumberFont_Pictures;
        if (font != NULL) {
            VCALL(font, IMAGELIST_DELETE, 1);
            NumberFont_Pictures = NULL;
        }
    }

    /* the pictures' file name at self + 0xb8, a std::string released by hand */
    uint32_t name_text = *(uint32_t *)(self + 0xb8);
    if (name_text != 0) {
        uint8_t users = *(uint8_t *)(name_text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, name_text - 1);
        } else {
            *(uint8_t *)(name_text - 1) = (uint8_t)(users - 1);
        }
    }
    *(uint32_t *)(self + 0xb8) = 0;
    *(uint32_t *)(self + 0xbc) = 0;
    *(uint32_t *)(self + 0xc0) = 0;

    /* reset the ImageList base of the Layout at self + 0x38, then free everything it loaded */
    *(uint32_t *)(self + 0x38) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self + 0x38, 0x7fffffff);

    /* the images vector of that ImageList, an OwnedPtr per picture */
    uint32_t first = *(uint32_t *)(self + 0x98);
    uint32_t last = *(uint32_t *)(self + 0x9c);

    CALL(OwnVec_DestroyRange, first, last);
    *(uint32_t *)(self + 0x9c) = first;

    uint32_t entry = *(uint32_t *)(self + 0x98);
    while (entry != first) {
        CALL(OwnedPtr_Delete, (uint8_t *)entry, 0);
        entry += 8;
    }

    CALL(Mem_Free, *(uint32_t *)(self + 0x98));
    *(uint32_t *)(self + 0x98) = 0;
    *(uint32_t *)(self + 0x9c) = 0;
    *(uint32_t *)(self + 0xa0) = 0;

    CALL(AssetList_Destruct, self + 0x38);
    return CALL(ScreenObject_Destruct, self);
}
