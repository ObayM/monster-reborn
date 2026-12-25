#include "../types/sound.h"

/* walks the sound set and asks every sound to reload itself if its buffer was lost */
GAME_FN(0x55eef0, CDECLCALL, uint32_t, Sound_ReloadAllLost, (void)) {
    uint32_t *sentinel = (uint32_t *)Sound_SetHead;
    uint32_t *node = FIELD(uint32_t *, sentinel, 0);

    while (node != sentinel) {
        Sound *sound = FIELD(Sound *, node, 0xc);
        VCALL(sound, SOUND_RELOAD_IF_LOST);
        CALL(SoundSetIterator_Increment, &node);
        sentinel = (uint32_t *)Sound_SetHead;
    }
    return 0;
}
