#include "../decomp.h"

/* Sets effect and music volume from a step of 0 to 15. */
GAME_FN(0x5c0390, CDECLCALL, uint8_t, Audio_SetVolumeStep, (uint32_t step)) {
    if (Audio_IsReady == 0) {
        return 0;
    }
    if ((uint8_t)step > 0xf) {
        return 0;
    }
    uint32_t volume = Audio_VolumeSteps[step & 0xff];
    CALL(Sfx_SetVolume, &volume);
    CALL(Audio_SetMusicVolume, &volume);
    return 1;
}
