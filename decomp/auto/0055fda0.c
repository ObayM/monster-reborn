#include "../decomp.h"

/* sets bit 0 of a global byte, then calls 0x5c387c with 0x4481f0 */
GAME_FN(0x55fda0, CDECLCALL, uint32_t, sub_55fda0, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
