#include "../decomp.h"

/* marks a global as initialized once and registers a callback */
GAME_FN(0x55c080, CDECLCALL, uint32_t, sub_55c080, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    const uint8_t al = 1;
    if ((cl & al) == 0) {
        cl = (uint8_t)(cl | al);
        GAME_VAR(uint8_t, StaticInit_Guard) = cl;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
