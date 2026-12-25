#include "../decomp.h"

/* registers a callback/label (address PoolTree_StaticDestruct) with the handler at Exit_Register */
GAME_FN(0x54a400, CDECLCALL, uint32_t, PoolTree_AtExit, (void)) {
    return CALL(Exit_Register, AT_PoolTree_StaticDestruct);
}
