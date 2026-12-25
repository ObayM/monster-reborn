#include "../types/tutorial.h"

/* constructor: runs base initializers, sets vtables and default fields */
GAME_FN(0x48cae0, THISCALL, void *, TutorialBustUp_Construct, (TutorialBustUp *self, uint32_t side)) {
    CALL(ScreenObject_Construct, self, 1);
    CALL(AssetList_Construct, &self->pictures.list);

    self->pictures.list.images.alloc = (uint8_t)side;
    self->pictures.list.images.first = NULL;
    self->pictures.list.images.last = NULL;
    self->pictures.list.images.end = NULL;
    self->pictures.list.has_load_options = 0;
    self->pictures.list.load_option_c = 0;
    self->pictures.list.load_option_b = 0;
    self->pictures.list.load_option_a = 0;
    self->pictures.name.alloc = (uint8_t)side;
    self->pictures.name.text = NULL;
    self->pictures.name.length = 0;
    self->pictures.name.room = 0;

    self->pictures.list.vtbl = ADDR(Layout_Vtable);

    self->object.vtbl = ADDR(TutorialBustUp_Vtable);
    self->object.layer = 0x700;
    self->slide = 0;
    self->frame = 0;
    self->blink_time = 0;
    self->unknown_24 = 0;

    CALL(TutorialBustUp_SetSide, self, side);
    self->shown = 0;

    return self;
}
