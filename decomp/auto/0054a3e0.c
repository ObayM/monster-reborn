#include "../decomp.h"

/* invokes the method on global object PoolTree_Object with two adjacent stack-byte output parameters */
GAME_FN(0x54a3e0, CDECLCALL, uint32_t, PoolTree_ConstructGlobal, (void)) {
    uint32_t slot = ORIG_STACK(uint32_t, 0x0);
    return CALL(PoolTree_Construct, (uint8_t *)ADDR(PoolTree_Object), (uint8_t *)&slot + 3, (uint8_t *)&slot + 2);
}
