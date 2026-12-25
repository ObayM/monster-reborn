#include "../types/deck_windows.h"

/* Destructor: releases the text layout reference, the buttons, both picture sets and the control base */
GAME_FN(0x474a90, THISCALL, uint32_t, WarningWindow_Destruct, (WarningWindow *self)) {
    CALL(Surface_Destruct, &self->text);

    /* the text layout reference: unlink it, or drop the object it still owns when it is empty */
    TextLayoutRef *ref = &self->text_layout;
    SharedRef *layout = &ref->layout;
    layout->vtbl = ADDR(SharedRef_TextLayoutVtable);
    if (layout->next != NULL) {
        if (layout->next == layout) {
            if (layout->obj != NULL) {
                uint32_t vtable = *(uint32_t *)layout->obj;
                CALL_THIS(*(uint32_t *)vtable, layout->obj, 1);
            }
        } else {
            layout->next->prev = layout->prev;
            layout->prev->next = layout->next;
        }
        layout->prev = NULL;
        layout->next = NULL;
    }
    layout->obj = NULL;
    layout->vtbl = ADDR(BaseRef_Vtable);
    ref->vtbl = ADDR(TextLayoutRef_BaseVtable);

    CALL(Array_DestructEach, &self->ok, 0xc8, 1, AT_Button_Destruct);

    CALL(String_Tidy, &self->scroll.pictures.name, 1);
    self->scroll.pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &self->scroll.pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->scroll.pictures.list.images);
    CALL(OwnVec_Clear, &self->scroll.pictures.list.images);
    CALL(AssetList_Destruct, &self->scroll.pictures);

    self->scroll.control.vtbl = ADDR(Control_Vtable);
    self->scroll.control.game.vtbl = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, &self->scroll.control.game);
    self->scroll.control.game.vtbl = ADDR(BaseRef_Vtable);

    SharedRef *last = (SharedRef *)self->panel.buttons.last;
    SharedRef *entry = (SharedRef *)self->panel.buttons.first;
    while (entry != last) {
        uint32_t vtable = entry->vtbl;
        CALL_THIS(*(uint32_t *)vtable, entry, 0);
        entry++;
    }

    CALL(Mem_Free, self->panel.buttons.first);
    self->panel.buttons.first = NULL;
    self->panel.buttons.last = NULL;
    self->panel.buttons.end = NULL;

    CALL(String_Tidy, &self->panel.pictures.name, 1);
    self->panel.pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &self->panel.pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->panel.pictures.list.images);
    CALL(OwnVec_Clear, &self->panel.pictures.list.images);
    CALL(AssetList_Destruct, &self->panel.pictures);

    return CALL(ScreenObject_Destruct, self);
}
