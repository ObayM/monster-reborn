#include "../types/deck_card_info.h"
#include "../pictures.h"

/* Builds the deck card panel and every object embedded in it. */
GAME_FN(0x46ee40, THISCALL, DeckCardInfo *, DeckCardInfo_Construct, (DeckCardInfo *self)) {
    CALL(CardInfo_Construct, &self->info);

    self->mode = 0;
    self->turn_time = 0x80;
    self->turn_state = 0;
    self->previous_card = -1;

    CALL(AssetList_Construct, &self->pictures);
    self->pictures.list.vtbl = ADDR(ImageList_BaseVtable);
    CALL(Vector_Construct, &self->pictures.list.images);
    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    self->pictures.list.has_load_options = 0;
    self->pictures.list.load_option_c = 0;
    self->pictures.list.load_option_b = 0;
    self->pictures.list.load_option_a = 0;

    self->pictures.name.alloc = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, &self->pictures.name, 0);
    self->pictures.list.vtbl = ADDR(Layout_Vtable);

    CALL(Surface_Construct, &self->picture);
    CALL(DetailBar_Construct, &self->scroll);

    self->info.vtbl = ADDR(DeckCardInfo_Vtable);
    CALL(DeckCardInfo_SetMode, self, 1);
    VCALL(&self->picture, SURFACE_CREATE_CLEARED, 0xd9, 0x258, 0);

    self->picture.keep_pixels = 1;
    self->info.left = 0x11;
    self->info.top = 0x186;
    self->info.right = 0xb4;
    self->info.bottom = 0x21a;
    self->info.scroll = (DetailScrollBar *)&self->scroll;

    return self;
}
