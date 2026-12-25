#include "../decomp.h"

GAME_FN(0x560e20, CDECLCALL, uint32_t, StaticInit_560e20, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
