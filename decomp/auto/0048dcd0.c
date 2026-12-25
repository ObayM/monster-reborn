#include "../types/tutorial.h"

/* counts down both chat line timers and hides a balloon when its timer runs out */
GAME_FN(0x48dcd0, THISCALL, uint32_t, Chat_Update, (Chat *self)) {
    for (uint32_t player = 0; player < 2; player++) {
        if (self->time_left[player] != 0 && --self->time_left[player] == 0) {
            self->balloons[player].active = 0;
        }
    }
    return (uint32_t)(self + 1);
}
