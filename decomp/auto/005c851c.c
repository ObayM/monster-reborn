#include "../decomp.h"

/* the per-thread _doserrno, 0xc bytes into the per-thread data */
GAME_FN(0x5c851c, CDECLCALL, uint32_t, Crt_GetDosErrnoPtr, (void)) {
    return CALL(Crt_GetPtd) + 0xc;
}
