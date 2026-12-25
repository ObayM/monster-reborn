#include "../decomp.h"

/* marks global state once and registers a callback/function pointer */
GAME_FN(0x548050, CDECLCALL, uint32_t, sub_548050, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
