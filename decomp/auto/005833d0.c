#include "../cards.h"

GAME_FN(0x5833d0, CDECLCALL, uint32_t, CanUse_FusionGate, (Effect *effect, uint32_t arg, uint32_t targets)) {
    if ((effect->from & 0x3000) == 0x1000)
        return CALL(CanUse_Polymerization, effect, arg, targets);
    return 1;
}
