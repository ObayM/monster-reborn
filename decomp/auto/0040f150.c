#include "../decomp.h"

/* constructs the global random number generator object */
GAME_FN(0x40f150, CDECLCALL, uint32_t, Rand_ConstructGlobal, (void)) {
    Rand_Twister[0] = ADDR(Rand_Vtable);
    Rand_TwisterIndex = 0x271;
    return ADDR(Rand_Twister);
}
