#include "../decomp.h"

/* thin cdecl wrapper that forwards three args to the thiscall target with global this at PlaceMarks_Instance */
GAME_FN(0x486d00, CDECLCALL, uint32_t, PlaceMarks_Release, (uint32_t a, uint32_t b, uint32_t c)) {
    return CALL(PlaceMarks_ReleaseAt, (uint32_t)PlaceMarks_Instance, a, b, c);
}
