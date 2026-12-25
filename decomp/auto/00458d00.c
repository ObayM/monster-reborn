#include "../types/screen_object.h"

/* what the duel transition tracks that the fade touches: active flag, a hand-shake byte, and two timers */
typedef struct DuelTransition {
    uint32_t vtbl;      /* 0x00 */
    uint8_t active;     /* 0x04 */
    uint8_t notified;   /* 0x05 */
    uint8_t pad[2];
    uint32_t state;     /* 0x08 */
    uint32_t pad2;
    uint32_t step;      /* 0x10 */
} DuelTransition;

/* constructor: sets the vtable and the fade color, and wakes the duel transition up the first time */
GAME_FN(0x458d00, THISCALL, uint32_t *, SceneFade_Construct, (ScreenObject *self)) {
    CALL(ScreenObject_Construct, self, 2);
    self->vtbl = ADDR(SceneFade_Vtable);
    self->layer = 0xffffff00;

    DuelTransition *transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
    if (transition != NULL && transition->active == 0) {
        transition->notified = 1;
        transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
        transition->state = 0;
        transition = (DuelTransition *)(uintptr_t)DuelTransition_Instance;
        transition->step = 0x20;
    }
    return (uint32_t *)self;
}
