#include "../decomp.h"

/* Releases the mark on a place, or adds a released one. */
GAME_FN(0x486cc0, CDECLCALL, uint32_t, PlaceMarks_ShowTribute, (uint32_t a, uint32_t b)) {
    return CALL(PlaceMarks_AddOrReleaseTribute, (uint32_t)PlaceMarks_Instance, a, b, 0);
}
