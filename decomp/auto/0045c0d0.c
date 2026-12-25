#include "../decomp.h"

/* calls an init routine, then tail-calls the real handler */
GAME_FN(0x45c0d0, CDECLCALL, uint32_t, Hand_InitPositions, (void)) {
    CALL(Hand_ConstructPositions);
    return CALL(Hand_RegisterPositionsDtor);
}
