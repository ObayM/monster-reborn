#include "../types/music.h"

/* A song counts as playing while its position is still being reported and it has a buffer to fill. */
GAME_FN(0x490bf0, THISCALL, uint32_t, Music_IsPlaying, (uint8_t *self)) {
    /* this is the player interface at Music + 0x6c; the vbtable at Music + 0x10 says where it sits */
    uint32_t vbtable = FIELD(uint32_t, self, -0x5c);
    uint32_t iface_delta = FIELD(uint32_t, (void *)vbtable, 4);
    uint32_t iface = iface_delta + (uint32_t)self - 0x5c;
    uint32_t vtbl = *(uint32_t *)iface;
    uint32_t result = CALL_THIS(*(uint32_t *)(vtbl + MUSIC_GET_POSITION_MS), (void *)iface);

    if ((int32_t)result >= 0 && FIELD(uint8_t, self, -0x55) == 0 && FIELD(uint32_t, self, -0x18) != 0) {
        return 1;
    }
    return 0;
}
