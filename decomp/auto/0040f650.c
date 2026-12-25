#include "../decomp.h"

/* returns id plus 2 when Language_Get says no language is set yet */
GAME_FN(0x40f650, CDECLCALL, int32_t, Language_AdjustId, (int32_t id)) {
    if ((uint16_t)CALL(Language_Get) == 0) return id + 2;
    return id;
}
