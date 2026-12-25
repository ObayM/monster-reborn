#include "../decomp.h"

/* sets a one-shot init flag, then registers callback 0x4481f0 */
GAME_FN(0x4a6320, CDECLCALL, uint32_t, sub_4a6320, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = cl | 1;
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
