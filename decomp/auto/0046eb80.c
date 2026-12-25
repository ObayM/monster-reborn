#include "../types/thin_scroll_bar.h"

/* destructor */
GAME_FN(0x46eb80, THISCALL, void, DetailBar_Destruct, (ThinScrollBar *self)) {
    Layout *pictures = &self->pictures;
    char *text = pictures->name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);
    Vector *images = &pictures->list.images;
    uint8_t *last = images->last;
    uint8_t *first = images->first;
    CALL(OwnVec_Erase, images, first, last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, pictures);

    self->control.vtbl = ADDR(Control_Vtable);
    SharedRef *game = &self->control.game;
    game->vtbl = ADDR(MouseRef_Vtable);
    SHARED_REF_LEAVE(game, VCALL(obj, 0x24, 1))
    game->vtbl = ADDR(BaseRef_Vtable);
}
