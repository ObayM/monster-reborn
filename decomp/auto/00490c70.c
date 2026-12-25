#include "../types/music.h"

/* sets the sound object's frequency, accepting 0 or the range 100..100000 */
GAME_FN(0x490c70, THISCALL, uint32_t, Music_SetFrequency, (uint8_t *self, uint32_t value)) {
    uint8_t *base = self - *(uint32_t *)(self - 4);
    Music *music = (Music *)(base - 0x6c);
    void *sound = (void *)music->dsound_buffer;
    if (sound == NULL) {
        return 1;
    }
    if ((value > 99 && value < 0x186a1) || value == 0) {
        if (CALL_STD(*(uint32_t *)(*(uint32_t *)sound + 0x44), sound, value) == 0) {
            return 0;
        }
    }
    return 2;
}
