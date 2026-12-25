#include "../types/card_album.h"

/* destructor: releases the layout's name string and pictures, then resets the control base and leaves the mouse's ring */
GAME_FN(0x47ce00, THISCALL, void, AlbumScrollBar_Destruct, (AlbumScrollBar *self)) {
    uint32_t text = (uint32_t)self->pictures.name.text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;

    Layout *pictures = &self->pictures;
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);
    Vector *images = &pictures->list.images;
    CALL(OwnVec_Erase, images, (OwnedPtr *)images->first, (OwnedPtr *)images->last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, pictures);

    Control *control = (Control *)self;
    SharedRef *game = &control->game;
    control->vtbl = ADDR(Control_Vtable);
    game->vtbl = ADDR(MouseRef_Vtable);
    if (game->next) {
        if (game->next == game) {
            if (game->obj) VCALL(game->obj, 0x24, 1);
        } else {
            game->next->prev = game->prev;
            game->prev->next = game->next;
        }
        game->prev = NULL;
        game->next = NULL;
    }
    game->obj = NULL;
    game->vtbl = ADDR(BaseRef_Vtable);
}
