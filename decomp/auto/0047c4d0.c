#include "../types/life_display.h"

/* life points can't go below zero */
GAME_FN(0x47c4d0, THISCALL, void, LifeDisplay_SetLife, (LifeDisplay *display, int32_t points)) {
    display->life = points < 0 ? 0 : points;
}
