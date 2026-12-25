#include "../types/place_marks.h"

/* lets the fusion mark on a place run to its end, if there is one */
GAME_FN(0x487df0, THISCALL, uint32_t, PlaceMarks_ReleaseAt, (PlaceMarks *self, uint32_t player, uint32_t place, uint32_t serial)) {
    uint32_t mark = CALL(PlaceMarks_Find, self, player, place, serial);
    if (mark != 0) {
        return VCALL((ScreenObject *)(uintptr_t)mark, PLACEMARK_RELEASE);
    }
    return 0;
}
