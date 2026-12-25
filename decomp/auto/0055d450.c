#include "../decomp.h"

/* constructor: builds 4 sub-objects at +4, a member at +0x48, sets vtables and clears fields */
GAME_FN(0x55d450, THISCALL, uint32_t, Transition_Construct, (uint32_t self)) {
    CALL(Array_ConstructEach, self + 4, 0x10, 4, AT_SurfaceRef_ConstructEmpty, AT_SharedRef_DestructLayer);
    CALL(Slide_Construct, self + 0x48);
    FIELD(uint32_t, self, 0x74) = 0;
    FIELD(uint32_t, self, 0x70) = ADDR(SceneStackRef_Vtable);
    FIELD(uint32_t, self, 0x7c) = 0;
    FIELD(uint32_t, self, 0x78) = 0;
    FIELD(uint32_t, self, 0) = ADDR(Transition_Vtable);
    FIELD(uint8_t, self, 0x44) = 0;
    FIELD(uint8_t, self, 0x45) = 0;
    FIELD(uint8_t, self, 0x80) = 0;
    CALL(Slide_SetRange, self + 0x48, 0, 0x100, 0x10);
    return self;
}
