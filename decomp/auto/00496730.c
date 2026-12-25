#include "../decomp.h"

/* one-time init: sets a global flag and registers a callback */
GAME_FN(0x496730, CDECLCALL, uint32_t, Init_496730, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
