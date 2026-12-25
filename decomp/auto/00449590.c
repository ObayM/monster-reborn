#include "../types/field_view.h"

static void Name_Free(String *name)
{
    char *text = name->text;
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = (uint8_t)(users - 1);
    }
    String_Reset(name);
}

static void GroundPictures_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &layout->list.images);
    CALL(OwnVec_Clear, &layout->list.images);
    CALL(AssetList_Destruct, layout);
}

static void Images_Destroy(Vector *images)
{
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL(OwnVec_Clear, images);
}

static void FieldPictures_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    Images_Destroy(&layout->list.images);
    CALL(AssetList_Destruct, layout);
}

GAME_FN(0x449590, THISCALL, uint32_t, FieldView_Destruct, (FieldView *self)) {
    SharedRef *current = &self->current;
    current->vtbl = ADDR(LayerRef_Vtable);
    SHARED_REF_LEAVE(current, VCALL(obj, 0, 1))
    current->vtbl = ADDR(BaseRef_Vtable);

    CALL(ScreenObject_Destruct, &self->fade);
    GroundPictures_Destruct(&self->ground_pictures);
    FieldPictures_Destruct(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}
