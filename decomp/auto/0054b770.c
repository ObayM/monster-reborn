#include "../decomp.h"

/* constructor: sets vtable, clears flag/count fields, then initializes sub-object */
GAME_FN(0x54b770, THISCALL, void *, Obj_Construct_54b770, (void *self)) {
    FIELD(uint8_t, self, 0x4) = 0;
    FIELD(uint32_t, self, 0x8) = 0;
    FIELD(uint32_t, self, 0x0) = 0x5dcad0;
    CALL(Slot_SetObject, self);
    return self;
}
