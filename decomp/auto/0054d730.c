#include "../decomp.h"

/* registers the routine at SurfaceFactory_StaticDestruct with the game's exit/cleanup handler */
GAME_FN(0x54d730, CDECLCALL, uint32_t, SurfaceFactory_AtExit, (void)) {
    return CALL(Exit_Register, AT_SurfaceFactory_StaticDestruct);
}
