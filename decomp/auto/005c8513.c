#include "../decomp.h"

/* calls a helper and returns its result offset by 8 */
GAME_FN(0x5c8513, CDECLCALL, uint32_t, Crt_GetErrnoPtr, (void)) {
    return CALL(Crt_GetPtd) + 8;
}
