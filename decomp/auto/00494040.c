#include "../decomp.h"

/* registers a one-time startup handler with the engine */
GAME_FN(0x494040, CDECLCALL, uint32_t, sub_494040, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
