#include "../types/trunk_panel.h"

/* tears down the trunk panel: its rows, pictures, scroll bar and everything they share */
GAME_FN(0x46c5f0, THISCALL, uint32_t, TrunkPanel_Destruct, (TrunkPanel *self)) {
    self->base.vtbl = ADDR(TrunkPanel_Vtable);

    TrunkPanel_SlideX = 0;
    TrunkPanel_ScrollPending = 0;
    TrunkPanel_ListStale = 0;

    CALL(Array_DestructEach, self->limits, 0xd8, 10, AT_Label_Destruct);
    CALL(Array_DestructEach, self->copies, 0xd8, 10, AT_Label_Destruct);

    /* the sort order label gives up its share of the pictures all labels share */
    self->sort_order.base.vtbl = ADDR(Label_Vtable);
    {
        uint32_t users = Label_Users - 1;
        Label_Users = users;
        if (users == 0) {
            void *pictures = (void *)(uintptr_t)Label_Pictures;
            if (pictures) {
                VCALL(pictures, IMAGELIST_DELETE, 1);
                Label_Pictures = 0;
            }
        }
    }
    CALL(Surface_Destruct, &self->sort_order.surface);
    CALL(ScreenObject_Destruct, &self->sort_order.base);

    /* the sort kind label, the same again */
    self->sort_kind.base.vtbl = ADDR(Label_Vtable);
    {
        uint32_t users = Label_Users - 1;
        Label_Users = users;
        if (users == 0) {
            void *pictures = (void *)(uintptr_t)Label_Pictures;
            if (pictures) {
                VCALL(pictures, IMAGELIST_DELETE, 1);
                Label_Pictures = 0;
            }
        }
    }
    CALL(Surface_Destruct, &self->sort_kind.surface);
    CALL(ScreenObject_Destruct, &self->sort_kind.base);

    CALL(Array_DestructEach, self->columns[4], 0xd8, 10, AT_Label_Destruct);
    CALL(Array_DestructEach, self->columns[3], 0xd8, 10, AT_Label_Destruct);
    CALL(Array_DestructEach, self->columns[2], 0xd8, 10, AT_Label_Destruct);
    CALL(Array_DestructEach, self->columns[1], 0xd8, 10, AT_Label_Destruct);
    CALL(Array_DestructEach, self->columns[0], 0xd8, 10, AT_Label_Destruct);
    CALL(Array_DestructEach, self->names, 0xdc, 10, AT_TextSprite_Destruct);
    CALL(Array_DestructEach, self->buttons, 0xc8, 8, AT_Button_Destruct);

    CALL(Surface_Destruct, &self->surface);

    char *text = self->pictures.name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0u || count == 0xffu) CALL(Mem_Free, users);
        else *users = (uint8_t)(count - 1u);
    }
    String_Reset(&self->pictures.name);

    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures.list);

    CALL(String_Tidy, &self->scroll.pictures.name, 1);

    self->scroll.pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->scroll.pictures.list, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->scroll.pictures.list.images);
    CALL(OwnVec_Clear, &self->scroll.pictures.list.images);
    CALL(AssetList_Destruct, &self->scroll.pictures.list);

    self->scroll.control.vtbl = ADDR(Control_Vtable);
    self->scroll.control.game.vtbl = ADDR(MouseRef_Vtable);

    {
        SharedRef *game = &self->scroll.control.game;
        SharedRef *next = game->next;
        if (next) {
            if (next == game) {
                /* the ring holds only this reference: let the referenced object go */
                void *obj = game->obj;
                if (obj)
                    VCALL(obj, 0x24, 1);
            } else {
                next->prev = game->prev;
                game->prev->next = game->next;
            }
            game->prev = NULL;
            game->next = NULL;
        }
        game->obj = NULL;
        game->vtbl = ADDR(BaseRef_Vtable);
    }

    return CALL(ScreenObject_Destruct, self);
}
