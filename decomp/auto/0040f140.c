#include "../decomp.h"

GAME_FN(0x40f140, CDECLCALL, uint32_t, Rand_StaticInit, (void)) {
    CALL(Rand_ConstructGlobal);
    return CALL(Rand_RegisterExit);
}
