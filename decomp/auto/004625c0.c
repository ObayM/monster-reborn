#include "../types/panel.h"

/* destructor: the sort buttons, then what Panel and its Layout own */
GAME_FN(0x4625c0, THISCALL, uint32_t, SortPanel_Destruct, (SortPanel *self)) {
    CALL(Array_DestructEach, self->buttons, sizeof(Button), 7, AT_Button_Destruct);

    Vector *buttons = &self->panel.buttons;
    SharedRef *ref = (SharedRef *)buttons->first;
    SharedRef *end = (SharedRef *)buttons->last;
    for (; ref != end; ref++)
        VCALL(ref, 0, 0);
    CALL(Mem_Free, buttons->first);
    buttons->first = NULL;
    buttons->last = NULL;
    buttons->end = NULL;

    Layout *pictures = &self->panel.pictures;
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
    uint32_t moved = CALL(Vector8_MoveObjects, images[2], images[2], images[1]);
    uint32_t old_end = images[2];
    CALL(OwnVec_DestroyRange, moved, old_end);
    images[2] = moved;

    for (uint32_t image = images[1]; image != moved; image += sizeof(OwnedPtr))
        CALL(OwnedPtr_Delete, image, 0);

    CALL(Mem_Free, images[1]);
    images[1] = 0;
    images[2] = 0;
    images[3] = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
