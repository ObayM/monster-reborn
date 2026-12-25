#include "../decomp.h"

/* marks an initialization flag set and registers a callback */
GAME_FN(0x43e070, CDECLCALL, uint32_t, Popup_StaticInit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
