#include "../types/sound.h"

/* Stops everything and deletes the sounds. */
GAME_FN(0x560100, THISCALL, void, SoundList_Clear, (SoundList *self)) {
    uint32_t *vtbl = (uint32_t *)self->list.vtbl;
    CALL_THIS(vtbl[5], self, 0x7fffffff);

    char *begin = (char *)FIELD(uint32_t, self, 0x60);
    char *end = (char *)FIELD(uint32_t, self, 0x64);
    for (char *entry = begin; entry != end; entry += 8) {
        if (*(uint8_t *)entry != 0) {
            Sound *sound = (Sound *)FIELD(uint32_t, entry, 4);
            if (sound != NULL) {
                uint32_t *sound_vtbl = (uint32_t *)sound->vtbl;
                CALL_THIS(sound_vtbl[0], sound, 1);
            }
        }
    }
    FIELD(uint32_t, self, 0x64) = (uint32_t)begin;
}
