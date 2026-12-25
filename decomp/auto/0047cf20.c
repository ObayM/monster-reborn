#include "../types/asset_list.h"
#include "../types/card_album.h"
#include "../types/font.h"

/* Destroys the album card detail panel: its scroll bar, both picture layouts and the card info base. */
GAME_FN(0x47cf20, THISCALL, uint32_t, AlbumCardInfo_Destruct, (AlbumCardInfo *self))
{
    CALL(String_Tidy, &self->scroll.pictures.name, 1);

    FIELD(uint32_t, self, 0x2d0) = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), (uint8_t *)self + 0x2d0, 0x7fffffff);

    CALL(OwnVec_DeleteAll, &self->scroll.pictures.list.images);
    CALL(OwnVec_Clear, &self->scroll.pictures.list.images);
    CALL(AssetList_Destruct, (AssetList *)&self->scroll.pictures.list);

    Control *bar = (Control *)&self->scroll;
    bar->vtbl = ADDR(Control_Vtable);
    bar->game.vtbl = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, &bar->game);
    bar->game.vtbl = ADDR(BaseRef_Vtable);

    uint32_t text = FIELD(uint32_t, self, 0x260);
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (void *)(text - 1));
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
    String_Reset(&self->pictures.name);

    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);

    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, (AssetList *)&self->pictures.list);

    self->info.vtbl = ADDR(CardInfo_Vtable);

    FIELD(uint32_t, self->info.text_sprite, 0) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);
    CALL(Font_Destruct, (Font *)(self->info.text_sprite + 0x80));
    CALL(Surface_Destruct, (Surface *)self->info.text_sprite);

    CALL(SharedRef_DestructTextLayout, &self->info.text_layout.layout);
    self->info.text_layout.vtbl = ADDR(TextLayoutRef_BaseVtable);

    self->info.style.vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    CALL(SharedRef_Release, &self->info.style);
    self->info.style.vtbl = ADDR(BaseRef_Vtable);

    CALL(String_Tidy, &self->info.html, 1);
    CALL(String_Tidy, &self->info.pictures.name, 1);
    CALL(ImageList_Destruct, &self->info.pictures.list);
    CALL(CardArt_DestructBase, (uint32_t *)&self->info.art_user_vtbl);

    return CALL(ScreenObject_Destruct, self);
}
