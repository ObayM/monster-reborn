#include "../decomp.h"

/* forwards three arguments to PlaceMarks_FindOrAddFusion as a thiscall on the global object at PlaceMarks_Instance */
GAME_FN(0x486ce0, CDECLCALL, uint32_t, PlaceMarks_AddFusion, (uint32_t a0, uint32_t a1, uint32_t a2)) {
    return CALL(PlaceMarks_FindOrAddFusion, (uint32_t)PlaceMarks_Instance, a0, a1, a2);
}
