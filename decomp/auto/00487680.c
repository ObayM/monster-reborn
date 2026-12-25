#include "../types/place_marks.h"

/* Frees the pictures' name string, resets the layout, and tears the rest down. */
GAME_FN(0x487680, THISCALL, uint32_t, FusionMark_Destruct, (FusionMark *mark)) {
    char *text = mark->pictures.name.text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t shares = *users;
        if (shares == 0 || shares == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(shares - 1);
        }
    }

    mark->pictures.name.text = NULL;
    mark->pictures.name.length = 0;
    mark->pictures.name.room = 0;
    mark->pictures.list.vtbl = ADDR(ImageList_Vtable);

    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &mark->pictures, 0x7fffffff);
    CALL(OwnVec_Erase, &mark->pictures.list.images, mark->pictures.list.images.first, mark->pictures.list.images.last);
    CALL(OwnVec_Clear, &mark->pictures.list.images);
    CALL(AssetList_Destruct, &mark->pictures);
    return CALL(ScreenObject_Destruct, mark);
}
