#include "../decomp.h"

/* returns a pointer 0xc bytes into the object produced by Crt_GetPtd */
GAME_FN(0x5c851c, CDECLCALL, uint32_t, Crt_GetDosErrnoPtr, (void)) {
    return CALL(Crt_GetPtd) + 0xc;
}
