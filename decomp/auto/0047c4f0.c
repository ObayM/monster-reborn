#include "../types/life_display.h"

/* records a life point change to count off later; if a hold is still set, clears it instead */
GAME_FN(0x47c4f0, THISCALL, void, LifeDisplay_Change, (LifeDisplay *display, int32_t change, uint32_t source, uint32_t hold)) {
    if (display->hold != 0) {
        CALL(LifeDisplay_ClearHold, display);
        return;
    }
    display->source = source;
    display->time = 0;
    display->change = change;
    display->hold = (uint8_t)hold;
    CALL(Sound_Play, change >= 0 ? 0x1000001f : 0x10000009, 0);
}
