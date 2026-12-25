#include "../decomp.h"

/* ensures the one-time flag at StaticInit_Guard is set, then registers the handler 0x4481f0 */
GAME_FN(0x54d6b0, CDECLCALL, uint32_t, sub_54d6b0, (void)) {
    uint8_t v = StaticInit_Guard;
    if ((v & 1) == 0) {
        StaticInit_Guard = v | 1;
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
