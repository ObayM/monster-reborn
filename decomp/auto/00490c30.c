#include "../types/music.h"

/* adjusts this, then asks the sound object for its frequency into a stack slot; -1 without one, -2 if the call fails */
GAME_FN(0x490c30, THISCALL, uint32_t, Music_GetFrequency, (uint8_t *self)) {
    uint8_t *base = self - *(uint32_t *)(self - 4);
    Music *music = (Music *)(base - 0x6c);
    uint32_t frequency = (uint32_t)base;
    void *sound = (void *)music->dsound_buffer;
    if (sound == NULL) {
        return 0xffffffff;
    }
    if (CALL_STD(*(uint32_t *)(*(uint32_t *)sound + 0x20), sound, &frequency) != 0) {
        return 0xfffffffe;
    }
    return frequency;
}
