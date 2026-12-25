#include "../types/dash_rect.h"

/* destructor */
GAME_FN(0x46a930, THISCALL, uint32_t, DashRect_Destruct, (DashRect *self)) {
    CALL(Surface_Destruct, &self->surface);

    Layout *pictures = &self->pictures;
    char *text = pictures->name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    uint32_t *images = (uint32_t *)&pictures->list.images;
    uint32_t first = images[1];
    uint32_t last = images[2];
    for (uint32_t image = first; image != last; image += sizeof(OwnedPtr))
        CALL(OwnedPtr_Delete, image, 0);
    images[2] = first;
    /* first is still the same, so this never runs; it is what the inlined clear left behind */
    for (uint32_t image = images[1]; image != first; image += sizeof(OwnedPtr))
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, images[1]);
    images[1] = 0;
    images[2] = 0;
    images[3] = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
