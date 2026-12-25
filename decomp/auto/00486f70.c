#include "../types/place_marks.h"

/* releases a reference-counted member, resets subobjects, and runs base cleanup */
GAME_FN(0x486f70, THISCALL, uint32_t, TributeMark_Destruct, (TributeMark *self)) {
    char *text = self->pictures.name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t users_count = *users;
        if (users_count == 0 || users_count == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = users_count - 1;
        }
    }
    String_Reset(&self->pictures.name);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);
    CALL(OwnVec_Erase, &self->pictures.list.images,
              self->pictures.list.images.first,
              self->pictures.list.images.last);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures.list);
    return CALL(ScreenObject_Destruct, self);
}
