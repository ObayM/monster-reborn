#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x4968e0, THISCALL, void, Drawable_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = ADDR(Drawable_Vtable);
}
