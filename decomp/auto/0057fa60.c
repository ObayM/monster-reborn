#include "../types/duel.h"

/* Can be used while the other player has the right face-up spell on the table */
GAME_FN(0x57fa60, CDECLCALL, uint32_t, CanUse_WeatherReport, (Effect *effect)) {
    int32_t found = (int32_t)CALL(Field_FindFaceUpSpell, 1 - effect->player, 0x15b);
    return found >= 0 ? 1u : 0u;
}
