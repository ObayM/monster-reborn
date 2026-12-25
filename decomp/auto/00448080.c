#include "../types/button.h"
#include "../pictures.h"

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

static void Images_Destroy(Vector *images)
{
    uint8_t *first = images->first;
    CALL_THIS(AT_OwnVec_DestroyRange, images, first, images->last);
    images->last = first;
    for (OwnedPtr *picture = (OwnedPtr *)images->first; picture != (OwnedPtr *)first; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
}

static void Layout_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    Images_Destroy(&layout->list.images);
    CALL(AssetList_Destruct, layout);
}

GAME_FN(0x448080, THISCALL, uint32_t, Button_Destruct, (Button *self)) {
    SharedRef *mouse = &self->input;
    mouse->vtbl = ADDR(InputRef_Vtable);
    SHARED_REF_LEAVE(mouse, VCALL(obj, 0x24, 1))
    mouse->vtbl = ADDR(BaseRef_Vtable);

    Layout_Destruct(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}
