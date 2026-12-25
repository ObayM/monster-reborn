#include "../decomp.h"

/* Sets effect and music volume from a step of 0 to 15. */
GAME_FN(0x5c0390, CDECLCALL, uint8_t, Audio_SetVolumeStep, (uint32_t param_1)) {
    uint32_t slot;
    if (Audio_IsReady == 0) {
        return 0;
    }
    if ((uint8_t)param_1 > 0xf) {
        return 0;
    }
    slot = GAME_VAR(uint32_t, ADDR(Audio_VolumeSteps) + (param_1 & 0xff) * 4);
    CALL(Sfx_SetVolume, &slot);
    CALL(Audio_SetMusicVolume, &slot);
    return 1;
}
