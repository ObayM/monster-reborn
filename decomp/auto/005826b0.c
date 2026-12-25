#include "../decomp.h"

GAME_FN(0x5826b0, CDECLCALL, int32_t, CanUse_GroundCollapse, (void)) {
    int32_t a = (int32_t)CALL(Field_CountFreeZones, 1u);
    int32_t b = (int32_t)CALL(Field_CountFreeZones, 0u);
    return (a + b) > 1;
}
