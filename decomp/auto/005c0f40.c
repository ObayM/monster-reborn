#include "../decomp.h"

/* 0 to 127 becomes -10000 to 0, in hundredths of a decibel. */
GAME_FN(0x5c0f40, CDECLCALL, int32_t, Audio_VolumeToDecibels, (int32_t *p)) {
    int32_t v = *p;
    if (v > 0x7f || v < 0) {
        return 0;
    }
    return (v * 10000) / 0x7f - 10000;
}
