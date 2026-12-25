#include "../types/card_view.h"
#include "../types/number_font.h"

/* lets go of the shared pile pictures when the last pile that uses them is gone */
static void ReleasePilePictures(void) {
    Pile_PictureRefs--;
    if (Pile_PictureRefs != 0)
        return;
    if (Pile_Pictures) {
        VCALL(Pile_Pictures, IMAGELIST_DELETE, 1);
        Pile_Pictures = NULL;
    }
}

/* lets go of the shared card back pictures and the icon list when the last card view is gone */
static void ReleaseCardViewPictures(void) {
    CardView_Refs--;
    if (CardView_Refs != 0)
        return;
    if (CardView_BackPictures) {
        CALL(CardPictures_Delete, CardView_BackPictures, 1);
        CardView_BackPictures = 0;
    }
    if (CardView_Icons) {
        VCALL(CardView_Icons, IMAGELIST_DELETE, 1);
        CardView_Icons = NULL;
    }
}

/* destructs one of the piles: its vtable and shared pictures, then the CardView base destructor */
static void DestructPile(Pile *pile) {
    pile->vtbl = ADDR(Pile_Vtable);
    ReleasePilePictures();
    CALL(CardView_Destruct, pile);
}

/* the CardView base destructor, which the original wrote out for the grave and fusion piles */
static void DestructCardViewBase(Pile *pile) {
    CardView *view = (CardView *)pile;
    view->vtbl = ADDR(CardView_Vtable);
    ReleaseCardViewPictures();
    CALL(NumberFont_Destruct, (NumberFont *)&view->number_vtbl);
    CALL(CardArt_Destruct, &view->art);
    CALL(ScreenObject_Destruct, view);
}

GAME_FN(0x44c9a0, THISCALL, void, SideViews_Destruct, (SideViews *self)) {
    DestructPile(&self->banished);

    Pile *pile = &self->grave;
    pile->vtbl = ADDR(Pile_Vtable);
    ReleasePilePictures();
    DestructCardViewBase(pile);

    pile = &self->fusion;
    pile->vtbl = ADDR(Pile_Vtable);
    ReleasePilePictures();
    DestructCardViewBase(pile);

    DestructPile(&self->deck);

    CALL(Array_DestructEach, &self->table[16], 0x10, 5, AT_SharedRef_DestructCardView);
    CALL(Array_DestructEach, &self->table, 0x10, 0x10, AT_SharedRef_DestructCardView);

    SharedRef *ref = (SharedRef *)self->hand.first;
    SharedRef *end = (SharedRef *)self->hand.last;
    while (ref != end) {
        VCALL(ref, 0, 0);   /* each reference's own virtual destructor */
        ref++;
    }
    CALL(Mem_Free, self->hand.first);
    self->hand.first = NULL;
    self->hand.last = NULL;
    self->hand.end = NULL;
}
