#include "../types/tutorial.h"

/* moves the picture in or out, ticks the animation frame and resets the blink timer at random */
GAME_FN(0x48cc10, THISCALL, uint32_t, TutorialBustUp_Update, (TutorialBustUp *self)) {
    if (self->shown == 0) {
        uint32_t slide = (uint32_t)self->slide;
        uint32_t amount = (self->slide > 0) ? 0x10u : 0u;
        self->slide = (int32_t)(slide - amount);
    } else {
        uint32_t slide = (uint32_t)self->slide;
        uint32_t amount = (self->slide < 0x100) ? 0x10u : 0u;
        self->slide = (int32_t)(slide + amount);
    }

    self->frame = (self->frame + 1) & 0xff;
    self->blink_time = self->blink_time + 1;

    uint32_t r = CALL(Random_Next, (uint32_t *)ADDR(Rand_Twister));
    r &= 0x3f;
    if (r == 0)
        self->blink_time = 0;
    return r;
}
