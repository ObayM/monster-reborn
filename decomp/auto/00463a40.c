#include "../types/image_list.h"
#include "../types/label.h"

/* destructor: resets vtable, releases a global singleton when the refcount hits zero, destroys members */
GAME_FN(0x463a40, THISCALL, uint32_t, Label_Destruct, (Label *self)) {
    self->base.vtbl = ADDR(Label_Vtable);
    Label_Users = Label_Users - 1;
    if (Label_Users == 0 && Label_Pictures != 0) {
        uint32_t pictures = Label_Pictures;
        VCALL(pictures, IMAGELIST_DELETE, 1);
        Label_Pictures = 0;
    }
    CALL(Surface_Destruct, &self->surface);
    return CALL(ScreenObject_Destruct, self);
}
