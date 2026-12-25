#include "../decomp.h"

/* registers a callback (at WipeCosines_StaticDestruct) with the routine at Exit_Register */
GAME_FN(0x558b20, CDECLCALL, uint32_t, WipeCosines_AtExit, (void)) {
    return CALL(Exit_Register, AT_WipeCosines_StaticDestruct);
}
