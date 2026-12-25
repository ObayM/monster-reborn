#include "../types/bust_up.h"

static void Name_Release(String *s)
{
    if (s->text) {
        uint8_t *users = (uint8_t *)s->text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(s);
}

static void Layout_Free(Layout *layout)
{
    Name_Release(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &layout->list, 0x7fffffff);

    Vector *images = &layout->list.images;
    OwnedPtr *first = (OwnedPtr *)images->first;
    OwnedPtr *last = (OwnedPtr *)images->last;
    for (OwnedPtr *image = first; image != last; image++)
        CALL(OwnedPtr_Delete, image, 0);
    images->last = (uint8_t *)first;
    for (OwnedPtr *image = (OwnedPtr *)images->first; image != first; image++)
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    CALL(AssetList_Destruct, &layout->list);
}

/* destructor of the base: frees the pictures, then the base class */
GAME_FN(0x415f30, THISCALL, uint32_t, BustUpResult_DestructBase, (BustUpResult *self)) {
    Layout_Free(&self->pictures);
    return CALL(ScreenObject_Destruct, self);
}
