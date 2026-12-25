#include "../types/bust_up.h"

/* Frees the trial panel's pictures, their file name and the base objects. */
GAME_FN(0x417bd0, THISCALL, uint32_t, TrialPanel_Destruct, (TrialPanel *self)) {
    String *name = &self->pictures.name;
    Vector *images = &self->pictures.list.images;

    char *text = name->text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = count - 1;
        }
    }
    name->text = NULL;
    name->length = 0;
    name->room = 0;
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);

    uint8_t *first = images->first;
    uint8_t *last = images->last;
    for (uint8_t *it = first; it != last; it += 8)
        CALL(OwnedPtr_Delete, it, 0);
    images->last = first;
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    CALL(AssetList_Destruct, &self->pictures.list);
    return CALL(ScreenObject_Destruct, self);
}
