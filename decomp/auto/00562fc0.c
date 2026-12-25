#include "../decomp.h"

GAME_FN(0x562fc0, CDECLCALL, uint32_t, StaticInit_562fc0, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        StaticInit_Guard = (uint8_t)(cl | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
