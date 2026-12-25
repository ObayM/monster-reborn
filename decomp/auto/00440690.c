#include "../decomp.h"

/* forwards to CardView_Construct with the current this pointer and argument -1 */
GAME_FN(0x440690, THISCALL, uint32_t, PositionDialog_ConstructCard, (uint8_t *self)) {
    return CALL(CardView_Construct, self, -1);
}
