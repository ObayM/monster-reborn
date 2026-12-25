#include "../decomp.h"

/* sets a one-time init flag, then registers callback 0x4481f0 */
GAME_FN(0x54bb70, CDECLCALL, uint32_t, sub_54bb70, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
