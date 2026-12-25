#include "../types/card_info.h"
#include "../types/tutorial.h"

/* the first step of a layout's destructor */
static inline void Layout_Unload(Layout *layout) {
    layout->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], layout, 0x7fffffff);
}

/* lets go of a name's text */
static inline void Name_Release(char *text) {
    if (!text) return;
    uint8_t users = text[-1];
    if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
    else text[-1] = users - 1;
}

GAME_FN(0x48d4c0, THISCALL, uint32_t, Tutorial_Destruct, (Tutorial *self)) {
    CALL(ScreenObject_Destruct, &self->spotlight);

    TextLayoutRef *text = (TextLayoutRef *)self->balloon.text_layout;
    text->layout.vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, &text->layout);
    text->layout.vtbl = ADDR(BaseRef_Vtable);
    text->vtbl = ADDR(TextLayoutRef_BaseVtable);
    Layout *pictures = &self->balloon.pictures;
    CALL(String_Tidy, &pictures->name, 1);
    Layout_Unload(pictures);
    CALL(OwnVec_DeleteAll, &pictures->list.images);
    CALL(OwnVec_Clear, &pictures->list.images);
    CALL(AssetList_Destruct, pictures);
    CALL(ScreenObject_Destruct, &self->balloon);

    pictures = &self->bust_up.pictures;
    CALL(String_Tidy, &pictures->name, 1);
    Layout_Unload(pictures);
    CALL(OwnVec_Erase, &pictures->list.images, pictures->list.images.first, pictures->list.images.last);
    CALL(OwnVec_Clear, &pictures->list.images);
    CALL(AssetList_Destruct, pictures);
    CALL(ScreenObject_Destruct, &self->bust_up);

    Name_Release(self->back.name.text);
    String_Reset(&self->back.name);
    Layout_Unload(&self->back);
    CALL(OwnVec_DeleteAll, &self->back.list.images);
    CALL(OwnVec_Clear, &self->back.list.images);
    CALL(AssetList_Destruct, &self->back);
    return CALL(ScreenObject_Destruct, self);
}
