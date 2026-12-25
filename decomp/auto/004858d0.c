#include "../types/tutorial.h"

GAME_FN(0x4858d0, THISCALL, uint32_t, TutorialMenu_Destruct, (TutorialMenu *self))
{
    uint8_t *text = self->unknown_220.first;
    if (text != NULL) {
        uint8_t *users = text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
    self->unknown_220.first = NULL;
    self->unknown_220.last = NULL;
    self->unknown_220.end = NULL;

    Layout *bust_pictures = &self->bust_up.pictures;
    CALL(String_Tidy, &bust_pictures->name, 1);
    bust_pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), bust_pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &bust_pictures->list.images);
    CALL(OwnVec_Clear, &bust_pictures->list.images);
    CALL(AssetList_Destruct, &bust_pictures->list);
    CALL(ScreenObject_Destruct, &self->bust_up.object);

    uint32_t *text_layout = (uint32_t *)self->balloon.text_layout;
    SharedRef *ref = (SharedRef *)(text_layout + 1);
    ref->vtbl = ADDR(SharedRef_TextLayoutVtable);
    CALL(SharedRef_Release, ref);
    ref->vtbl = ADDR(BaseRef_Vtable);
    text_layout[0] = ADDR(TextLayoutRef_BaseVtable);

    CALL(String_Tidy, &self->balloon.pictures.name, 1);
    CALL(ImageList_Destruct, &self->balloon.pictures.list);
    CALL(ScreenObject_Destruct, &self->balloon);

    CALL(String_Tidy, &self->pictures.name, 1);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    uint32_t result = CALL(AssetList_Destruct, &self->pictures.list);

    self->screen.vtbl = ADDR(Screen_BaseVtable);
    return result;
}
