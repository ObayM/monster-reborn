#include "../decomp.h"

/* ensures a one-shot init flag is set, then registers a callback */
GAME_FN(0x404430, CDECLCALL, uint32_t, RegisterInitCallback_404430, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = cl | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0u);
}
