#include "../decomp.h"

/* False silences the music without stopping it. */
GAME_FN(0x5c0360, CDECLCALL, uint32_t, Music_SetAudible, (uint32_t audible)) {
    if (Audio_IsReady == 0) {
        return 0;
    }
    uint32_t volume = (audible & 0xff) != 0 ? 0x7f : 0;
    CALL(Music_SetAudibleVolume, &volume);
    return 1;
}
