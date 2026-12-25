#include "../types/music.h"

/* A song counts as playing while its position is still being reported and it has a buffer to fill. */
GAME_FN(0x490bf0, THISCALL, uint32_t, Music_IsPlaying, (uint8_t *self)) {
    /* this is the player interface at Music + 0x6c; the vbtable at Music + 0x10 says where it sits */
    Music *music = (Music *)(self - 0x6c);
    uint32_t delta = FIELD(uint32_t, (void *)music->vbtable, 4);
    void *iface = (uint8_t *)&music->vbtable + delta;
    uint32_t position = VCALL(iface, MUSIC_GET_POSITION_MS);

    if ((int32_t)position >= 0 && !music->prepared && music->dsound_buffer != 0) {
        return 1;
    }
    return 0;
}
