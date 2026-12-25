#include "../types/tutorial.h"

/* constructor: builds the ScreenObject base and clears both flags */
GAME_FN(0x48d0d0, THISCALL, void *, Spotlight_Construct, (Spotlight *self)) {
    CALL(ScreenObject_Construct, self, 2);
    self->object.vtbl = ADDR(Spotlight_Vtable);
    self->wanted = 0;
    self->shown = 0;
    return self;
}
