#include "../decomp.h"

/* tail-calls the method at PlaceMarks_HideAll with `this` taken from a global singleton */
GAME_FN(0x486d20, CDECLCALL, uint32_t, PlaceMarks_ClearBusy, (void)) {
    return CALL(PlaceMarks_HideAll, (uint32_t)PlaceMarks_Instance);
}
