#include "../types/life_display.h"

GAME_FN(0x47c540, THISCALL, void, LifeDisplay_ClearHold, (LifeDisplay *display)) {
    display->hold = 0;
}
