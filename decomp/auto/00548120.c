#include "../decomp.h"

/* registers the cleanup of the owned pad list */
GAME_FN(0x548120, CDECLCALL, uint32_t, PadListRef_AtExit, (void)) {
    return CALL(Exit_Register, AT_PadListRef_StaticDestruct);
}
