#include "../types/screen.h"

/* destructor: releases the refcounted layout name, tears down the embedded image list, restores the base vtable */
GAME_FN(0x484d30, THISCALL, void, IntroScreen_Destruct, (IntroScreen *self)) {
    ImageList *list = &self->pictures.list;
    char *text = self->pictures.name.text;

    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    String_Reset(&self->pictures.name);
    list->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);
    CALL(OwnVec_Erase, &list->images, list->images.first, list->images.last);
    CALL(OwnVec_Clear, &list->images);
    CALL(AssetList_Destruct, list);
    self->screen.vtbl = ADDR(Screen_BaseVtable);
}
