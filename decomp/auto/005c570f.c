#include "../decomp.h"

/* one-time initialization via Crt_SetMbCp */
GAME_FN(0x5c570f, CDECLCALL, void, Crt_InitMbCp, (void)) {
    if (GAME_VAR(uint32_t, 0xa59704) == 0) {
        CALL(Crt_SetMbCp, 0xfffffffd);
        GAME_VAR(uint32_t, 0xa59704) = 1;
    }
}
