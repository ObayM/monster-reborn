#include "../types/screen.h"

/* lets a SharedRef go: removes it from its ring, deleting the object when it was the only holder */
static void SharedRef_Destruct(SharedRef *ref, uint32_t vtable)
{
    ref->vtbl = vtable;
    SharedRef *next = ref->next;
    if (next) {
        if (next == ref) {
            if (ref->obj)
                CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ref->obj, 0), 0), ref->obj, 1);
        } else {
            next->prev = ref->prev;
            ((SharedRef *)ref->prev)->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }
    ref->obj = NULL;
    ref->vtbl = ADDR(BaseRef_Vtable);
}

/* frees a layout's name and its pictures, then tears down the image list */
static void Layout_Destruct(Layout *layout)
{
    CALL(String_Tidy, &layout->name, 1);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), layout, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &layout->list.images);
    CALL(OwnVec_Clear, &layout->list.images);
    CALL(AssetList_Destruct, layout);
}

GAME_FN(0x484e50, THISCALL, void, TitleScreen_Destruct, (TitleScreen *self)) {
    SharedRef_Destruct(&self->message_box, ADDR(MessageBoxRef_Vtable));
    SharedRef_Destruct(&self->file_window, ADDR(FileWindowRef_Vtable));
    self->volume.vtbl = ADDR(Control_Vtable);
    self->volume.game.vtbl = ADDR(MouseRef_Vtable);
    CALL(SharedRef_Unlink, &self->volume.game);
    self->volume.game.vtbl = ADDR(BaseRef_Vtable);
    Layout_Destruct(&self->options);
    Layout_Destruct(&self->pictures);
    self->screen.vtbl = ADDR(Screen_BaseVtable);
}
