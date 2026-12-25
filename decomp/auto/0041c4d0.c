#include "../types/card_info.h"

/* lets go of the reference a control holds to the game: unhook it from the ring, delete the game when this was the last one */
static void Control_ReleaseGame(Control *control) {
    SharedRef *game = &control->game;
    control->vtbl = ADDR(Control_Vtable);
    game->vtbl = ADDR(MouseRef_Vtable);
    if (game->next != NULL) {
        if (game == game->next) {
            void *obj = game->obj;
            if (obj != NULL) {
                VCALL(obj, 0x24, 1);
            }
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

/* tears the detail panel down: its scroll bar, the duel pictures, then the card info and its text */
GAME_FN(0x41c4d0, THISCALL, uint32_t, DuelDetail_Destruct, (DuelDetail *self)) {
    Control_ReleaseGame(&self->scroll.control);

    char *name_text = self->pictures.name.text;
    if (name_text != NULL) {
        uint8_t *users = (uint8_t *)name_text - 1;
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);

    CALL_THIS(ImageList_Vtable[5], &self->pictures.list, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures.list);

    self->info.vtbl = ADDR(CardInfo_Vtable);
    FIELD(uint32_t, self->info.text_sprite, 0) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);  /* the TextSprite's vtable */
    CALL(Font_Destruct, &self->info.text_sprite[0x80]);
    CALL(Surface_Destruct, self->info.text_sprite);

    CALL(SharedRef_DestructTextLayout, &self->info.text_layout.layout);
    self->info.text_layout.vtbl = ADDR(TextLayoutRef_BaseVtable);

    self->info.style.vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    CALL(SharedRef_Release, &self->info.style);
    self->info.style.vtbl = ADDR(BaseRef_Vtable);

    CALL(String_Tidy, &self->info.html, 1);
    CALL(String_Tidy, &self->info.pictures.name, 1);
    CALL(ImageList_Destruct, &self->info.pictures.list);
    CALL(CardArt_DestructBase, &self->info.art_user_vtbl);

    return CALL(ScreenObject_Destruct, self);
}
