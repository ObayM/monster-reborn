#include "../pictures.h"
#include "../types/side_balance.h"

/* a number label's destructor written out. The last label gets rid of the pictures they share */
static void Label_Destruct(Label *label) {
    label->base.vtbl = ADDR(Label_Vtable);
    if (--Label_Users == 0 && Label_Pictures) {
        VCALL((Layout *)(uintptr_t)Label_Pictures, IMAGELIST_DELETE, 1);
        Label_Pictures = 0;
    }
    CALL(Surface_Destruct, &label->surface);
    CALL(ScreenObject_Destruct, label);
}

static void Name_Free(String *name) {
    char *text = name->text;
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = users - 1;
    }
    String_Reset(name);
}

static void Layout_Destruct(Layout *layout) {
    Name_Free(&layout->name);

    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);

    Vector *images = &layout->list.images;
    uint32_t first = (uint32_t)(uintptr_t)images->first;
    uint32_t last = (uint32_t)(uintptr_t)images->last;
    uint32_t moved = CALL(Vector8_MoveObjects, last, last, first);
    CALL(OwnVec_DestroyRange, moved, images->last);
    images->last = (uint8_t *)moved;
    for (OwnedPtr *picture = (OwnedPtr *)images->first; picture != (OwnedPtr *)moved; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, layout);
}

GAME_FN(0x4769e0, THISCALL, uint32_t, SideBalance_Destruct, (SideBalance *self)) {
    Label_Destruct(&self->numbers[1]);
    Label_Destruct(&self->numbers[0]);
    CALL(Array_DestructEach, self->panels, sizeof(Surface), 3, AT_Surface_Destruct);
    Layout_Destruct(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}
