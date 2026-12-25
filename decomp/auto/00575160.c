#include "../decomp.h"

/* turns a card up, or down again, without setting anything off */
GAME_FN(0x575160, CDECLCALL, uint32_t, Place_Reveal, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t flags = (param1 != 0) ? 0x8080 : 0x80;
    return CALL(Event_Post, flags, param2, param3, 0x100);
}
