#include "../types/transition.h"

/* constructor: builds 4 sub-objects at +4, a member at +0x48, sets vtables and clears fields */
GAME_FN(0x55d450, THISCALL, uint32_t, Transition_Construct, (Transition *self)) {
    CALL(Array_ConstructEach, &self->pictures[0], 0x10, 4, AT_SurfaceRef_ConstructEmpty, AT_SharedRef_DestructLayer);
    CALL(Slide_Construct, &self->progress);
    self->scenes.obj = 0;
    self->scenes.vtbl = ADDR(SceneStackRef_Vtable);
    self->scenes.prev = 0;
    self->scenes.next = 0;
    self->vtbl = ADDR(Transition_Vtable);
    self->active = 0;
    self->unknown_45 = 0;
    self->unknown_80 = 0;
    CALL(Slide_SetRange, &self->progress, 0, 0x100, 0x10);
    return (uint32_t)self;
}
