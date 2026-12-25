#include "../types/duel.h"

GAME_FN(0x569f70, CDECLCALL, uint32_t, Zone_IsFree, (uint32_t side, int32_t idx)) {
    if (PLACE_OF(side, idx)->card.id != 0)
        return 0;
    return CALL(Zone_IsUsable, side, idx) != 0;
}
