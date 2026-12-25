#include "../decomp.h"

GAME_FN(0x57fa60, CDECLCALL, uint32_t, CanUse_WeatherReport, (uint32_t param_1)) {
    uint8_t *p = (uint8_t *)param_1;
    int32_t result = (int32_t)CALL(Field_FindFaceUpSpell, 1u - (p[2] & 1u), 0x15b);
    return result >= 0 ? 1u : 0u;
}
