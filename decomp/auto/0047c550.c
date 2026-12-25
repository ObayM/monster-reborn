#include "../types/life_display.h"

GAME_FN(0x47c550, THISCALL, uint32_t, LifeDisplay_CancelChange, (LifeDisplay *display)) {
    display->change = 0;
    display->hold = 0;
    return 0;
}
