#include "../decomp.h"

/* sets a one-time init flag, then invokes the cdecl registration routine at 0x5c387c */
GAME_FN(0x417fc0, CDECLCALL, uint32_t, InitFlag_417fc0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(cl | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
