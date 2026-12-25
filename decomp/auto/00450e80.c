#include "../types/image_list.h"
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

/* deletes the pictures and gives back the vector's memory */
static void Images_Destroy(Vector *images)
{
    OwnedPtr *first = (OwnedPtr *)images->first;
    OwnedPtr *last = (OwnedPtr *)images->last;
    for (OwnedPtr *picture = first; picture != last; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    images->last = (uint8_t *)first;
    /* the deletes may have changed the vector, so it's read again */
    for (OwnedPtr *picture = (OwnedPtr *)images->first; picture != first; picture++)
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

/* lets go of the card art, then of the effect's pictures */
GAME_FN(0x450e80, THISCALL, uint32_t, BreakEffect_Destruct, (uint8_t *self)) {
    CALL(CardArt_Destruct, self + 0xac);
    Layout_Destruct((Layout *)(self + 0x20));
    return CALL(ScreenObject_Destruct, self);
}
