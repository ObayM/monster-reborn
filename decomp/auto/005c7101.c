#include "../decomp.h"

/* forwards to Crt_Unlock with argument 0xd, preserving the callee's return value */
GAME_FN(0x5c7101, CDECLCALL, uint32_t, Crt_UnlockExit, (void)) {
    return CALL(Crt_Unlock, 0xd);
}
