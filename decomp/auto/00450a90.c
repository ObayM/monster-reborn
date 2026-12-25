#include "../decomp.h"

/* Plays the start sound once and advances the animation time by 0x10; busy while the time is at most 0x180 */
GAME_FN(0x450a90, THISCALL, uint32_t, ShowCardEffect_Update, (void *self)) {
    if (FIELD(int32_t, self, 0x10) == 0) {
        CALL(Sound_Play, 0x1000000d, 0);
    }
    int32_t time = FIELD(int32_t, self, 0x10) + 0x10;
    FIELD(int32_t, self, 0x10) = time;
    uint32_t busy = time <= 0x180;
    FIELD(uint8_t, self, 0x04) = (uint8_t)busy;
    return ((uint32_t)time & 0xffffff00u) | busy;
}
