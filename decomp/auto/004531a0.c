#include "../types/screen_object.h"

/* Counts up and stays active for the first 24 frames. */
GAME_FN(0x4531a0, THISCALL, void, DisableEffect_Update, (uint8_t *self)) {
    int32_t count = FIELD(int32_t, self, 0x10) + 1;
    FIELD(int32_t, self, 0x10) = count;
    ((ScreenObject *)self)->active = (uint8_t)(count < 24);
}
