#include "../decomp.h"

/* initializes a one-time guard flag, then registers a callback */
GAME_FN(0x493750, CDECLCALL, uint32_t, sub_493750, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
