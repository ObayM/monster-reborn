#include "../decomp.h"

GAME_FN(0x5826b0, CDECLCALL, int32_t, CanUse_GroundCollapse, (void)) {
    int32_t free_zones = CALL(Field_CountFreeZones, 1);
    free_zones += CALL(Field_CountFreeZones, 0);
    return free_zones > 1;
}
