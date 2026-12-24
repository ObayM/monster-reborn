#include "../decomp.h"

/* one-time flag set, then invoke sub_5c387c with the function pointer 0x4481f0 */
GAME_FN(0x4ed6e0, CDECLCALL, uint32_t, sub_4ed6e0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl = (uint8_t)(cl | al);
        GAME_VAR(uint8_t, 0xa585a8) = cl;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
