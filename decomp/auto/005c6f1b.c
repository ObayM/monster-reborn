#include "../decomp.h"

/* the C library: exception data makes no sense, so the program ends */
GAME_FN(0x5c6f1b, CDECLCALL, uint32_t, inconsistency_5c6f1b, (void)) {
    if (GAME_VAR(uint32_t, 0x5f0fc4)) CALL_CDECL(GAME_VAR(uint32_t, 0x5f0fc4));
    return CALL(terminate_5c6eba);
}
