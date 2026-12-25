#include "../types/phase_buttons.h"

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

static void ButtonPictures_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    CALL(OwnVec_Erase, &layout->list.images, layout->list.images.first, layout->list.images.last);
    CALL(OwnVec_Clear, &layout->list.images);
    CALL(AssetList_Destruct, layout);
}

static void Images_Destroy(Vector *images)
{
    CALL(OwnVec_Erase, images, images->first, images->last);
    CALL(OwnVec_DestroyRange, images->first, images->last);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
}

static void NamePictures_Destruct(Layout *layout)
{
    Name_Free(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
    Images_Destroy(&layout->list.images);
    CALL(AssetList_Destruct, layout);
}

/* the phase buttons and the phase name banner inside them */
GAME_FN(0x44d250, THISCALL, uint32_t, DuelPhase_DestructParts, (PhaseButtons *self)) {
    ButtonPictures_Destruct(&self->pictures);
    NamePictures_Destruct(&self->name.pictures);
    CALL(ScreenObject_Destruct, &self->name);
    return CALL(ScreenObject_Destruct, self);
}
