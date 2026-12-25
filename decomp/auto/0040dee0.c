#include "../types/affect_marks.h"
#include "../pictures.h"

/* tears down the strip, the layout's name and picture list, then the base objects */
GAME_FN(0x40dee0, THISCALL, uint32_t, AffectMarks_Destruct, (AffectMarks *self)) {
    Layout *layout = &self->layout;
    Vector *images = &layout->list.images;

    CALL(Surface_Destruct, &self->strip);

    char *text = layout->name.text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = uses - 1;
        }
    }
    String_Reset(&layout->name);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);

    uint8_t *first = images->first;
    uint8_t *last = images->last;
    for (uint8_t *picture = first; picture != last; picture += 8)
        CALL(OwnedPtr_Delete, picture, 0);
    images->last = first;

    /* the deletes may have changed the list, so read it again */
    for (uint8_t *picture = images->first; picture != first; picture += 8)
        CALL(OwnedPtr_Delete, picture, 0);

    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;

    CALL(AssetList_Destruct, layout);
    return CALL(ScreenObject_Destruct, self);
}
