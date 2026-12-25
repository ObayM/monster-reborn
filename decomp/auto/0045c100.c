#include "../decomp.h"

/* registers a callback/exit handler at LAB_0045c110 with the runtime helper */
GAME_FN(0x45c100, CDECLCALL, uint32_t, Hand_RegisterPositionsDtor, (void)) {
    return CALL(Exit_Register, AT_Hand_DestroyPositions);
}
