#include "../types/sound.h"

/* clears an 8-byte slot in the sound array and destroys the sound it referenced */
GAME_FN(0x5602f0, THISCALL, uint32_t, SoundList_Unload, (SoundList *self, uint32_t index)) {
    SoundSlot *slot = &((SoundSlot *)self->sounds.first)[index];
    uint8_t active = slot->owns;

    slot->owns = 0;
    if (active == 0) {
        slot->sound = NULL;
        return 0;
    }

    Sound *sound = slot->sound;
    slot->sound = NULL;
    if (sound != NULL) {
        VCALL(sound, SOUND_DELETE, 1);
    }
    return 0;
}
