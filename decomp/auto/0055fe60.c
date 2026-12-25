#include "../decomp.h"

/* converts non-negative days, hours, minutes and milliseconds to total milliseconds */
GAME_FN(0x55fe60, STDCALL, int32_t, Time_DaysToMs, (uint32_t *out, int32_t days, int32_t hours, int32_t minutes, int32_t millis)) {
    if (days < 0 || hours < 0 || minutes < 0 || millis < 0) {
        return -1;
    }

    uint32_t totalHours = (uint32_t)hours + (uint32_t)days * 24;
    uint32_t totalMinutes = (uint32_t)minutes + totalHours * 60;
    *out = (uint32_t)millis + totalMinutes * 1000;
    return 0;
}
