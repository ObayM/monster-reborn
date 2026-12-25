#include "../types/attack_display.h"

/* destructor: releases the shared number font, the pictures' file name and the loaded pictures, then the base classes */
GAME_FN(0x413f50, THISCALL, uint32_t, AttackDisplay_Destruct, (AttackDisplay *self)) {
    self->number_vtbl = ADDR(NumberFont_Vtable);

    uint32_t font_users = NumberFont_Users - 1;
    NumberFont_Users = font_users;
    if (font_users == 0) {
        Layout *font = NumberFont_Pictures;
        if (font != NULL) {
            VCALL(font, IMAGELIST_DELETE, 1);
            NumberFont_Pictures = NULL;
        }
    }

    /* the pictures' file name, a std::string released by hand */
    char *name_text = self->pictures.name.text;
    if (name_text != NULL) {
        uint8_t users = *(uint8_t *)(name_text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, name_text - 1);
        } else {
            *(uint8_t *)(name_text - 1) = (uint8_t)(users - 1);
        }
    }
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;

    /* reset the ImageList base of the Layout, then free everything it loaded */
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);

    /* the images vector, an OwnedPtr per picture */
    Vector *images = &self->pictures.list.images;
    uint8_t *first = images->first;

    CALL(OwnVec_DestroyRange, first, images->last);
    images->last = first;

    for (OwnedPtr *pic = (OwnedPtr *)images->first; (uint8_t *)pic != first; pic++)
        CALL(OwnedPtr_Delete, pic, 0);

    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, &self->pictures.list);
    return CALL(ScreenObject_Destruct, self);
}
