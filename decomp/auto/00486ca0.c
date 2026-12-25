#include "../decomp.h"

/* wrapper that forwards two arguments plus a zero to the method at PlaceMarks_AddTribute on the global object */
GAME_FN(0x486ca0, CDECLCALL, uint32_t, PlaceMarks_AddHeldTribute, (uint32_t a, uint32_t b)) {
    return CALL(PlaceMarks_AddTribute, (uint32_t)PlaceMarks_Instance, a, b, 0);
}
