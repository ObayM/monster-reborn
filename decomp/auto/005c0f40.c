#include "../decomp.h"

/* 0 to 127 becomes -10000 to 0, in hundredths of a decibel. */
GAME_FN(0x5c0f40, CDECLCALL, int32_t, Audio_VolumeToDecibels, (int32_t *volume)) {
    int32_t value = *volume;
    if (value > 127 || value < 0) {
        return 0;
    }
    return (value * 10000) / 127 - 10000;
}
