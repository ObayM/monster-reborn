#include "../decomp.h"

/* sets bit 0 of a global flag once, then registers callback 0x4481f0 via 0x5c387c */
GAME_FN(0x54ad30, CDECLCALL, uint32_t, InitFlagAndRegister_54ad30, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        flag |= 1;
        StaticInit_Guard = flag;
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
