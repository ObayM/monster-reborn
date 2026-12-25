#include "../decomp.h"

/* sets an initialization flag once and registers a callback */
GAME_FN(0x43f0f0, CDECLCALL, uint32_t, Init_RegisterCallback_43f0f0, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
