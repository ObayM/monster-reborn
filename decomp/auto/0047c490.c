#include "../types/life_display.h"

GAME_FN(0x47c490, THISCALL, uint32_t, LifeDisplay_Delete, (LifeDisplay *display, uint32_t flags)) {
    CALL(LifeDisplay_Destruct, display);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, display);
    }
    return (uint32_t)display;
}
