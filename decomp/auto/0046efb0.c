#include "../types/deck_card_info.h"
#include "../pictures.h"

/* Destroys the deck card details panel and everything it owns: the scroll bar's layout,
 * the card picture surface and the base CardInfo object inside it. */
GAME_FN(0x46efb0, THISCALL, uint32_t, DeckCardInfo_Destruct, (DeckCardInfo *self)) {
    /* the scroll bar's layout: its name, its pictures, then the layout itself */
    CALL(String_Tidy, &self->scroll.pictures.name, 1);
    self->scroll.pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->scroll.pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->scroll.pictures.list.images);
    CALL(OwnVec_Clear, &self->scroll.pictures.list.images);
    CALL(AssetList_Destruct, &self->scroll.pictures);

    /* the scroll bar itself */
    self->scroll.control.vtbl = ADDR(Control_Vtable);
    self->scroll.control.game.vtbl = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, &self->scroll.control.game);
    self->scroll.control.game.vtbl = ADDR(BaseRef_Vtable);
    CALL(Surface_Destruct, &self->picture);

    /* lets go of the layout name at self + 0x270, written out as the destructor does it */
    {
        uint32_t text = *(uint32_t *)((uint8_t *)self + 0x270);
        if (text != 0) {
            uint8_t *users = (uint8_t *)(text - 1);
            uint8_t count = *users;
            if (count == 0 || count == 0xff) {
                CALL(Mem_Free, users);
            } else {
                *users = (uint8_t)(count - 1);
            }
        }
    }
    *(uint32_t *)((uint8_t *)self + 0x270) = 0;
    *(uint32_t *)((uint8_t *)self + 0x274) = 0;
    *(uint32_t *)((uint8_t *)self + 0x278) = 0;

    /* the panel's own pictures */
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures);

    /* the base CardInfo object */
    self->info.vtbl = ADDR(CardInfo_Vtable);
    FIELD(uint32_t, self->info.text_sprite, 0) = ADDR(TextLayoutRef_BaseVtable) + 0x30;
    CALL(Font_Destruct, self->info.text_sprite + 0x80);
    CALL(Surface_Destruct, (Surface *)self->info.text_sprite);

    CALL(SharedRef_DestructTextLayout, &self->info.text_layout.layout);
    self->info.text_layout.vtbl = ADDR(TextLayoutRef_BaseVtable);

    self->info.style.vtbl = ADDR(TextLayoutRef_BaseVtable) + 0x28;
    CALL(SharedRef_Release, &self->info.style);
    self->info.style.vtbl = ADDR(BaseRef_Vtable);
    CALL(String_Tidy, &self->info.html, 1);
    CALL(String_Tidy, &self->info.pictures.name, 1);

    CALL(ImageList_Destruct, &self->info.pictures.list);
    CALL(CardArt_DestructBase, &self->info.art_user_vtbl);
    return CALL(ScreenObject_Destruct, self);
}
