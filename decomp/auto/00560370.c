#include "../decomp.h"

GAME_FN(0x560370, CDECLCALL, uint32_t, StaticInit_560370, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flag | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
