#include "../decomp.h"

/* lazily initializes a global flag and registers a callback with the subsystem at 0x5c387c */
GAME_FN(0x494850, CDECLCALL, uint32_t, RegisterCallback_494850, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        cl |= 1;
        GAME_VAR(uint8_t, StaticInit_Guard) = cl;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
