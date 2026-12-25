#include "../types/card_view.h"

/* deletes a shared picture list once its pointer is set, for a count that just reached zero */
static void DeletePictures(Layout **pictures) {
    if (*pictures) {
        VCALL(*pictures, IMAGELIST_DELETE, 1);
        *pictures = NULL;
    }
}

/* lets go of the shared picture lists and the embedded card art, then runs the base destructor */
GAME_FN(0x43d330, THISCALL, uint32_t, Pile_Destruct, (Pile *self)) {
    CardArt *back;

    self->vtbl = ADDR(Pile_Vtable);
    if (--Pile_PictureRefs == 0) {
        DeletePictures(&Pile_Pictures);
    }

    self->vtbl = ADDR(CardView_Vtable);
    if (--CardView_Refs == 0) {
        back = (CardArt *)CardView_BackPictures;
        if (back != 0) {
            CALL(CardArt_Destruct, back);
            CALL(Mem_Free, back);
            CardView_BackPictures = 0;
        }
        DeletePictures(&CardView_Icons);
    }

    self->number_vtbl = ADDR(NumberFont_Vtable);
    if (--NumberFont_Users == 0) {
        DeletePictures(&NumberFont_Pictures);
    }

    CALL(CardArt_Destruct, &FIELD(CardArt, self, 0x54));
    return CALL(ScreenObject_Destruct, self);
}
