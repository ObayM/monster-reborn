#include "../decomp.h"

/* the per-thread errno, 8 bytes into the per-thread data */
GAME_FN(0x5c8513, CDECLCALL, uint32_t, Crt_GetErrnoPtr, (void)) {
    return CALL(Crt_GetPtd) + 8;
}
