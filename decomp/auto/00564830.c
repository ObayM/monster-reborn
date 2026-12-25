#include "../decomp.h"

GAME_FN(0x564830, CDECLCALL, uint32_t, StaticInit_564830, (void)) {
    uint8_t flag = StaticInit_Guard;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
