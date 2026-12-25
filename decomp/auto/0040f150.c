#include "../decomp.h"

/* initialize global object at Rand_Twister */
GAME_FN(0x40f150, CDECLCALL, uint32_t, Rand_ConstructGlobal, (void)) {
    GAME_VAR(uint32_t, ADDR(Rand_Twister)) = ADDR(Rand_Vtable);
    GAME_VAR(uint32_t, ADDR(Rand_TwisterIndex)) = 0x271;
    return ADDR(Rand_Twister);
}
