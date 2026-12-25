#include "../types/sound.h"

/* Unloads every sound in the set */
GAME_FN(0x55eeb0, CDECLCALL, uint32_t, Sound_StopAll, (void)) {
    if (Sound_SetCount == 0) return 0;
    uint32_t *head = GAME_VAR(uint32_t *, ADDR(Sound_SetHead));
    uint32_t *it = (uint32_t *)*head;
    while (it != GAME_VAR(uint32_t *, ADDR(Sound_SetHead))) {
        uint32_t *sound = (uint32_t *)it[3];
        VCALL(sound, SOUND_UNLOAD);
        CALL(SoundSetIterator_Increment, &it);
    }
    return 0;
}
