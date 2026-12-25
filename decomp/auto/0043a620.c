#include "../types/duel_list.h"

GAME_FN(0x43a620, THISCALL, uint32_t, DuelList_Destruct, (DuelList *self)) {
    self->popup.vtbl = ADDR(DuelList_Vtable);

    CALL(String_Tidy, &self->scroll.pictures.name, 1u);
    CALL(ImageList_Destruct, &self->scroll.pictures.list);

    self->scroll.control.vtbl = ADDR(Control_Vtable);
    self->scroll.control.game.vtbl = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, &self->scroll.control.game);
    self->scroll.control.game.vtbl = ADDR(BaseRef_Vtable);

    CALL(Mem_Free, self->cards.first);
    self->cards.first = NULL;
    self->cards.last = NULL;
    self->cards.end = NULL;

    CALL(Array_DestructEach, (uint32_t)self->slots, 0x10u, 5u, AT_SharedRef_DestructCardView);

    CALL(String_Tidy, &self->mark_pictures.name, 1u);
    self->mark_pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->mark_pictures.list, 0x7fffffffu);
    CALL(OwnVec_DeleteAll, &self->mark_pictures.list.images);
    CALL(OwnVec_Clear, &self->mark_pictures.list.images);
    CALL(AssetList_Destruct, &self->mark_pictures.list);

    CALL(String_Tidy, &self->pictures.name, 1u);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffffu);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures.list);

    self->popup.vtbl = ADDR(Popup_Vtable);
    return CALL(ScreenObject_Destruct, self);
}
