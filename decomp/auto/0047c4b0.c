#include "../types/life_display.h"

/* busy while the count-off time is still running, unless nothing is pending */
GAME_FN(0x47c4b0, THISCALL, uint32_t, LifeDisplay_IsBusy, (LifeDisplay *display)) {
    if (display->time >= 0x100 && (display->hold != 0 || display->change == 0)) {
        return 0;
    }
    return 1;
}
