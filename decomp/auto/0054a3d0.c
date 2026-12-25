#include "../decomp.h"

/* calls two initialization helpers in sequence */
GAME_FN(0x54a3d0, CDECLCALL, uint32_t, PoolTree_StaticInit, (void)) {
    CALL(PoolTree_ConstructGlobal);
    return CALL(PoolTree_AtExit);
}
