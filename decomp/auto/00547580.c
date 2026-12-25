#include "../decomp.h"

/* Sets a one-time initialization flag, then invokes the registered callback routine */
GAME_FN(0x547580, CDECLCALL, uint32_t, sub_547580, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
