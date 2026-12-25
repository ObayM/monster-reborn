#include "../decomp.h"

GAME_FN(0x566570, CDECLCALL, uint32_t, StaticInit_566570, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
