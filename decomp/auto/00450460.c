#include "../types/asset_list.h"
#include "../pictures.h"
#include "../types/screen_effect.h"

/* tears down the activate animation: its canvas, the picture list's name and pictures, then the screen object base */
GAME_FN(0x450460, THISCALL, uint32_t, ActivateEffect_Destruct, (ActivateEffect *self)) {
    CALL(Surface_Destruct, &self->canvas);

    char *name = self->pictures.name.text;
    if (name != NULL) {
        uint8_t *users = (uint8_t *)name - 1;
        uint8_t uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;

    ImageList *list = &self->pictures.list;
    list->vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), list, 0x7fffffff);

    OwnedPtr *start = (OwnedPtr *)list->images.first;
    OwnedPtr *last = (OwnedPtr *)list->images.last;
    for (OwnedPtr *picture = start; picture != last; picture++)
        CALL(OwnedPtr_Delete, picture, 0);
    list->images.last = (uint8_t *)start;

    OwnedPtr *restart = (OwnedPtr *)list->images.first;
    for (OwnedPtr *picture = restart; picture != start; picture++)
        CALL(OwnedPtr_Delete, picture, 0);

    CALL(Mem_Free, list->images.first);
    list->images.first = NULL;
    list->images.last = NULL;
    list->images.end = NULL;

    CALL(AssetList_Destruct, (AssetList *)list);

    return CALL(ScreenObject_Destruct, self);
}
