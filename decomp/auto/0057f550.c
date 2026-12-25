#include "../types/duel.h"

GAME_FN(0x57f550, CDECLCALL, int32_t, CanUse_EquipOrWhenLeft, (Effect *effect)) {
    return effect->part == 2 ? 2 : 1;
}
