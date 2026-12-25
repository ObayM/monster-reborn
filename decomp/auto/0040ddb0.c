#include "../types/image_list.h"

/* releases the layout's name, empties its picture vector, then runs the base cleanup */
GAME_FN(0x40ddb0, THISCALL, uint32_t, Layout_Destruct, (Layout *self)) {
    char *text = self->name.text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t user_count = *users;
        if (user_count == 0 || user_count == 0xff) {
            CALL(Mem_Free, (uint32_t)users);
        } else {
            *users = (uint8_t)(user_count - 1);
        }
    }
    self->name.text = NULL;
    self->name.length = 0;
    self->name.room = 0;
    self->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self, 0x7fffffff);

    Vector *images = &self->list.images;
    OwnedPtr *first = (OwnedPtr *)images->first;
    OwnedPtr *last = (OwnedPtr *)images->last;
    OwnedPtr *it = first;
    if (it != last) {
        do {
            CALL(OwnedPtr_Delete, it, 0);
            it += 1;
        } while (it != last);
    }
    images->last = (uint8_t *)first;
    OwnedPtr *cur = (OwnedPtr *)images->first;
    while (cur != first) {
        CALL(OwnedPtr_Destruct, cur);
        cur += 1;
    }
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    return CALL(AssetList_Destruct, self);
}
