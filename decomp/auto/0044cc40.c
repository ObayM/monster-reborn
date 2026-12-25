#include "../types/image_list.h"
#include "../types/life_display.h"

/* destructor: drops the shared number font pictures when the last user is gone, then the base part */
GAME_FN(0x44cc40, THISCALL, uint32_t, LifeDisplay_Destruct, (LifeDisplay *self)) {
    self->digits.vtbl = ADDR(NumberFont_Vtable);
    NumberFont_Users--;
    if (NumberFont_Users == 0 && NumberFont_Pictures) {
        VCALL(NumberFont_Pictures, IMAGELIST_DELETE, 1);
        NumberFont_Pictures = NULL;
    }
    return CALL(ScreenObject_Destruct, self);
}
