#include "../types/screen_object.h"

/* constructor: fills the header and inserts the object's address into the global set */
GAME_FN(0x45cf80, THISCALL, ScreenObject *, ScreenObject_Construct, (ScreenObject *self, uint32_t groups)) {
    self->vtbl = ADDR(ScreenObject_Vtable);
    self->active = 1;
    self->groups = groups;
    self->layer = 0;

    uint32_t key = (uint32_t)self;
    uint32_t inserted[2];
    CALL(ObjectSet_Insert, ADDR(ScreenObject_Set), inserted, &key);
    return self;
}
