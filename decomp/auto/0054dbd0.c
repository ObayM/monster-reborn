#include "../decomp.h"

/* registers SpareVector_StaticDestruct with the runtime, like atexit */
GAME_FN(0x54dbd0, CDECLCALL, uint32_t, SpareVector_AtExit, (void)) {
    return CALL(Exit_Register, AT_SpareVector_StaticDestruct);
}
