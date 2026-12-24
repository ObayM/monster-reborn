#include "../decomp.h"

/* sets an init flag and registers a callback with the resource/loader subsystem */
GAME_FN(0x4591a0, CDECLCALL, uint32_t, sub_4591a0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((1 & cl) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(cl | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0u);
}
