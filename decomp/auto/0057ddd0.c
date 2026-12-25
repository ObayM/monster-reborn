#include "../decomp.h"

/* posts an event (3) with a 1-bit flag read from byte 2 of the given object */
GAME_FN(0x57ddd0, CDECLCALL, uint32_t, sub_57ddd0, (uint32_t param_1)) {
    uint32_t v = FIELD(uint8_t, param_1, 2) & 1;
    CALL(Event_Post_578b80, v, 3);
    return 1;
}
