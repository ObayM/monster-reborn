#include "../types/deck_windows.h"

/* the String release as written out here, it stores the lowered count instead of counting down in place */
static void Release_Name(char *text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = (uint8_t)(count - 1);
    }
}

/* destructor: the two buttons, the pictures, then the base */
GAME_FN(0x473690, THISCALL, uint32_t, QuestionWindow_Destruct, (QuestionWindow *self)) {
    CALL(Array_DestructEach, self->buttons, sizeof(Button), 2, AT_Button_Destruct);

    /* the list of buttons: run each SharedRef's destructor, then free the array */
    SharedRef *end = (SharedRef *)self->panel.buttons.last;
    for (SharedRef *ref = (SharedRef *)self->panel.buttons.first; ref != end; ref++)
        VCALL(ref, 0, 0);
    CALL(Mem_Free, self->panel.buttons.first);
    self->panel.buttons.first = 0;
    self->panel.buttons.last = 0;
    self->panel.buttons.end = 0;

    Layout *pictures = &self->panel.pictures;
    Release_Name(pictures->name.text);
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    /* ImageList_Vtable + 0x14, the release-everything entry */
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    /* drop every picture: move the empty tail down over the whole range, then delete what is left */
    Vector *images = &pictures->list.images;
    uint32_t moved = CALL(Vector8_MoveObjects, images->last, images->last, images->first);
    CALL(OwnVec_DestroyRange, moved, images->last);
    images->last = (uint8_t *)moved;
    for (uint8_t *image = images->first; image != (uint8_t *)moved; image += sizeof(OwnedPtr))
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, images->first);
    images->first = 0;
    images->last = 0;
    images->end = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}
