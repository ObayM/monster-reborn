#include "../types/match.h"

/* deletes one of the shared card picture lists */
static void Prize_DeleteCardList(Layout **slot)
{
    Layout *list = *slot;
    if (list) {
        VCALL(list, IMAGELIST_DELETE, 1);
        *slot = NULL;
    }
}

GAME_FN(0x445260, THISCALL, uint32_t, Prize_Destruct, (Prize *self)) {
    char *text = self->pictures.name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    String_Reset(&self->pictures.name);

    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures, 0x7fffffff);
    Vector *images = &self->pictures.list.images;
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL(OwnVec_Clear, images);
    CALL(AssetList_Destruct, &self->pictures.list);
    CALL(Surface_Destruct, &self->new_mark);
    CALL(Surface_Destruct, &self->title);

    self->card_pictures = ADDR(CardArt_Vtable);
    CardArt_Users = CardArt_Users - 1;
    if (CardArt_Users == 0) {
        Prize_DeleteCardList(&CardArt_FullList);
        Prize_DeleteCardList(&CardArt_MiniList);
    }

    CALL(Array_DestructEach, self->sparks, 0x20, 8, 0x445230);
    /* the three text sprites of the card names */
    CALL(Array_DestructEach, (uint8_t *)self + 0x40, 0xdc, 3, AT_TextSprite_Destruct);

    return CALL(ScreenObject_Destruct, self);
}
