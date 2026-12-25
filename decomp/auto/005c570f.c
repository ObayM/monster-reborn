#include "../decomp.h"

/* one-time initialization via Crt_SetMbCp */
GAME_FN(0x5c570f, CDECLCALL, void, Crt_InitMbCp, (void)) {
    if (Codepage_InitGuard == 0) {
        CALL(Crt_SetMbCp, 0xfffffffd);
        Codepage_InitGuard = 1;
    }
}
