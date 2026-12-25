#include "../decomp.h"

/* sets a global init flag, then registers a callback */
GAME_FN(0x47fc50, CDECLCALL, uint32_t, InitFlagAndRegister_47fc50, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
