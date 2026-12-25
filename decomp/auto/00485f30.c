#include "../types/screen.h"

/* destructor of the ending screen: releases the layout's name string, empties the picture list and falls back to the plain screen vtable */
GAME_FN(0x485f30, THISCALL, void, EndingScreen_Destruct, (uint8_t *self)) {
    Layout *pictures = (Layout *)(self + 0x10);
    char *text = pictures->name.text;

    if (text != NULL) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    OwnedPtr *last = (OwnedPtr *)pictures->list.images.last;
    OwnedPtr *first = (OwnedPtr *)pictures->list.images.first;
    CALL(OwnVec_Erase, &pictures->list.images, first, last);

    CALL(OwnVec_Clear, &pictures->list.images);
    CALL(AssetList_Destruct, &pictures->list);

    ((Screen *)self)->vtbl = ADDR(Screen_BaseVtable);
}
