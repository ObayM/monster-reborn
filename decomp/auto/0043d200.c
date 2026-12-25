#include "../types/card_view.h"

/* destructor: steps back through Pile, CardView and the number font, releasing each shared global it was the last user of */
GAME_FN(0x43d200, THISCALL, uint32_t, BanishedPile_Destruct, (CardView *self)) {
    self->vtbl = ADDR(Pile_Vtable);
    if (--Pile_PictureRefs == 0) {
        Layout *pictures = Pile_Pictures;
        if (pictures != NULL) {
            VCALL(pictures, IMAGELIST_DELETE, 1);
            Pile_Pictures = NULL;
        }
    }

    self->vtbl = ADDR(CardView_Vtable);
    if (--CardView_Refs == 0) {
        CardArt *back = (CardArt *)CardView_BackPictures;
        if (back != NULL) {
            CALL(CardArt_Destruct, back);
            CALL(Mem_Free, back);
            CardView_BackPictures = 0;
        }

        Layout *icons = CardView_Icons;
        if (icons != NULL) {
            VCALL(icons, IMAGELIST_DELETE, 1);
            CardView_Icons = NULL;
        }
    }

    self->number_vtbl = ADDR(NumberFont_Vtable);
    if (--NumberFont_Users == 0) {
        Layout *pictures = NumberFont_Pictures;
        if (pictures != NULL) {
            VCALL(pictures, IMAGELIST_DELETE, 1);
            NumberFont_Pictures = NULL;
        }
    }

    CALL(CardArt_Destruct, &self->art);
    return CALL(ScreenObject_Destruct, self);
}
