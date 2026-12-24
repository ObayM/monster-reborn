#include "../decomp.h"

/* splits a non-negative millisecond count into hours, minutes, seconds and milliseconds */
GAME_FN(0x55fdd0, STDCALL, int32_t, Time_SplitMs_55fdd0, (int32_t ms, int32_t *hours, int32_t *minutes, int32_t *seconds, int32_t *millis)) {
    int32_t totalSeconds;
    int32_t totalMinutes;

    if (ms < 0) {
        return -1;
    }

    *millis = ms % 1000;
    totalSeconds = ms / 1000;
    *seconds = totalSeconds % 60;
    totalMinutes = totalSeconds / 60;
    *minutes = totalMinutes % 60;
    *hours = totalMinutes / 60;
    return 0;
}
