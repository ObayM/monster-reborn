#include "../types/screen_object.h"

/* constructor: sets the vtable and the fade color, and wakes the duel transition up the first time */
GAME_FN(0x458d00, THISCALL, uint32_t *, SceneFade_Construct, (ScreenObject *self)) {
    CALL(ScreenObject_Construct, self, 2);
    self->vtbl = ADDR(SceneFade_Vtable);
    self->layer = 0xffffff00;

    void *transition = (void *)(uintptr_t)DuelTransition_Instance;
    if (transition != NULL && FIELD(uint8_t, transition, 0x04) == 0) {
        FIELD(uint8_t, transition, 0x05) = 1;
        transition = (void *)(uintptr_t)DuelTransition_Instance;
        FIELD(uint32_t, transition, 0x08) = 0;
        transition = (void *)(uintptr_t)DuelTransition_Instance;
        FIELD(uint32_t, transition, 0x10) = 0x20;
    }
    return (uint32_t *)self;
}
