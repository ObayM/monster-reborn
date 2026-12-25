#include "../decomp.h"

/* registers the cleanup of the hand position table with the runtime */
GAME_FN(0x45c100, CDECLCALL, uint32_t, Hand_RegisterPositionsDtor, (void)) {
    return CALL(Exit_Register, AT_Hand_DestroyPositions);
}
