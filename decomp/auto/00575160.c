#include "../decomp.h"

/* posts an event with flags derived from the first parameter */
GAME_FN(0x575160, CDECLCALL, uint32_t, sub_575160, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t flags = (param1 != 0) ? 0x8080 : 0x80;
    return CALL(Event_Post_5b9170, flags, param2, param3, 0x100);
}
