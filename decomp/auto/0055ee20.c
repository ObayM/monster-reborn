#include "../types/sound.h"

/* sets the frequency of the sound's buffer, only for 100..100000 Hz or 0 */
GAME_FN(0x55ee20, THISCALL, uint32_t, Sound_SetFrequency, (Sound *self, uint32_t frequency)) {
    void *buffer = (void *)self->buffer;
    if (!buffer) return 1;

    if ((frequency >= 100 && frequency <= 100000) || frequency == 0) {
        void *vtbl = *(void **)buffer;
        if (CALL_STD(FIELD(uint32_t, vtbl, 0x44), buffer, frequency) == 0) return 0;
    }
    return 2;
}
