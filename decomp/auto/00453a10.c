#include "../types/screen_object.h"

/* the spark animation around an Exodia piece: where it sits, how far it has got, and the duel object it belongs to */
struct ExodiaSpark {
    ScreenObject base;      /* 0x00 */
    uint32_t tick;          /* 0x10  the frame of the animation being shown */
    uint32_t x;             /* 0x14 */
    uint32_t y;             /* 0x18 */
    void *state;            /* 0x1c */
};

/* constructor: base setup, then the anchor position, layer and state pointer */
GAME_FN(0x453a10, THISCALL, void *, ExodiaSpark_Construct, (struct ExodiaSpark *self, uint32_t state, uint32_t x, uint32_t y)) {
    CALL(ScreenObject_Construct, self, 2);

    self->x = x;
    self->y = y;
    self->base.layer = y;
    self->tick = 0;
    self->state = (void *)(uintptr_t)state;
    self->base.vtbl = ADDR(ExodiaSpark_Vtable);

    return self;
}
