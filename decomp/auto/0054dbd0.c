#include "../decomp.h"

/* registers a callback/object at SpareVector_StaticDestruct with the runtime at Exit_Register */
GAME_FN(0x54dbd0, CDECLCALL, uint32_t, SpareVector_AtExit, (void)) {
    return CALL(Exit_Register, (uint32_t)AT_SpareVector_StaticDestruct);
}
