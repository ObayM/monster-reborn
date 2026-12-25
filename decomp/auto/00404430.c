#include "../decomp.h"

/* ensures a one-shot init flag is set, then registers a callback */
GAME_FN(0x404430, CDECLCALL, uint32_t, RegisterInitCallback_404430, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = cl | 1;
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
