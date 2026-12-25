#include "../types/dash_rect.h"
#include "../types/deck_table.h"

/* destructor, the only thing to take down is the dashed rectangle */
GAME_FN(0x463c00, THISCALL, uint32_t, SelectBox_Destruct, (SelectBox *self)) {
    DashRect *rect = (DashRect *)self->outline;
    CALL(Surface_Destruct, &rect->surface);

    Layout *pictures = &rect->pictures;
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
    CALL(OwnVec_DestroyRange, first, images[2]);
    images[2] = first;
    CALL(Mem_Free, images[1]);
    images[1] = 0;
    images[2] = 0;
    images[3] = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, rect);
}
