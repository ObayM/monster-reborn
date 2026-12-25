#include "../types/duel.h"

GAME_FN(0x596ba0, CDECLCALL, uint32_t, Ask_DesGardius, (Effect *effect, uint32_t arg))
{
    effect->part = 1;
    uint32_t result = CALL(Ask_EquipTarget, effect, arg);
    effect->part = 2;
    return result;
}
