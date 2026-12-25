#include "../types/bust_up.h"
#include "../pictures.h"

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

/* Releases the picture reference, layout name and image list before destroying the base objects. */
GAME_FN(0x416890, THISCALL, uint32_t, BustUpReaction_Destruct, (BustUpReaction *self)) {
    SharedRef *picture = &self->picture;
    picture->vtbl = ADDR(BustUpPictureRef_Vtable);
    if (picture->next != NULL) {
        if (picture->next == picture) {
            void *obj = picture->obj;
            if (obj != NULL)
                VCALL(obj, 0, 1);
        } else {
            picture->next->prev = picture->prev;
            picture->prev->next = picture->next;
        }
        picture->prev = NULL;
        picture->next = NULL;
    }
    picture->obj = NULL;
    picture->vtbl = ADDR(BaseRef_Vtable);

    Layout *pictures = &self->pictures;
    Name_Release(&pictures->name);
    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &pictures->list, 0x7fffffff);

    Vector *images = &pictures->list.images;
    OwnedPtr *first = (OwnedPtr *)images->first;
    CALL_THIS(AT_OwnVec_DestroyRange, images, first, images->last);
    images->last = (uint8_t *)first;
    for (OwnedPtr *image = (OwnedPtr *)images->first; image != first; image++)
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    CALL(AssetList_Destruct, &pictures->list);
    return CALL(ScreenObject_Destruct, self);
}
