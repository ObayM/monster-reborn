#include "../types/image_list.h"
#include "../types/number_font.h"

/* destructor: resets vtable, decrements global refcount, deletes shared singleton when it reaches zero */
GAME_FN(0x413e90, THISCALL, void, NumberFont_Destruct, (NumberFont *self)) {
    self->vtbl = ADDR(NumberFont_Vtable);
    --NumberFont_Users;
    if (NumberFont_Users == 0 && NumberFont_Pictures != NULL) {
        VCALL(NumberFont_Pictures, IMAGELIST_DELETE, 1);
        NumberFont_Pictures = NULL;
    }
}
