#include "../types/sound.h"

/* 1 in the low byte when the effect's sound is not playing, 0 when it is or the handle is bad;
 * the rest of the sound's return value is kept */
GAME_FN(0x5c0a40, CDECLCALL, uint32_t, Sfx_IsStopped, (uint32_t handle)) {
    int32_t idx = (int32_t)CALL(Sfx_GetIndex, handle);
    if (idx < 0) return (uint32_t)idx & ~0xff;
    uint32_t off = (uint32_t)idx * 0x18;
    uint32_t base = Sfx_Entries;
    uint32_t *sound = (uint32_t *)FIELD(uint32_t, base + off, 4);
    uint32_t playing = VCALL(sound, SOUND_IS_PLAYING);
    if ((playing & 0xff) != 0) return playing & ~0xff;
    return (playing & ~0xff) | 1;
}
