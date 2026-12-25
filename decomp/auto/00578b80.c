#include "../decomp.h"

/* posts event 0x62 (or 0x8062 when a nonzero context is given) */
GAME_FN(0x578b80, CDECLCALL, uint32_t, Event_Post_578b80, (uint32_t param_1, uint32_t param_2)) {
    uint32_t id = (param_1 != 0 ? 0x8000u : 0u) | 0x62u;
    return CALL(Event_Post_5b9170, id, param_2, 1, 0);
}
