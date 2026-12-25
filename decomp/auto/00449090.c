#include "../decomp.h"

GAME_FN(0x449090, CDECLCALL, uint32_t, sub_449090, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
