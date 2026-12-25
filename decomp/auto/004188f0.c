#include "../types/card_view.h"

/* destructor: resets vtables, releases shared refcounted statics, destroys members and base */
GAME_FN(0x4188f0, THISCALL, uint32_t, CardView_Destruct, (CardView *self)) {
    uint32_t pictures;

    self->vtbl = ADDR(CardView_Vtable);
    if (--CardView_Refs == 0) {
        pictures = CardView_BackPictures;
        if (pictures != 0) {
            CALL(CardArt_Destruct, pictures);
            CALL(Mem_Free, pictures);
            CardView_BackPictures = 0;
        }
        if (CardView_Icons != NULL) {
            VCALL(CardView_Icons, IMAGELIST_DELETE, 1);
            CardView_Icons = NULL;
        }
    }
    self->number_vtbl = ADDR(NumberFont_Vtable);
    if (--NumberFont_Users == 0) {
        if (NumberFont_Pictures != NULL) {
            VCALL(NumberFont_Pictures, IMAGELIST_DELETE, 1);
            NumberFont_Pictures = NULL;
        }
    }
    CALL(CardArt_Destruct, &self->art);
    return CALL(ScreenObject_Destruct, self);
}
