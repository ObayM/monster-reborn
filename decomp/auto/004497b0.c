#include "../decomp.h"

/* Marks the blocked zones of the one field view on the given player's side */
GAME_FN(0x4497b0, CDECLCALL, uint32_t, FieldView_ShowBlocked, (uint32_t mask)) {
    return CALL(FieldView_SetBlockedMask, FieldView_Instance, mask);
}
