#include "../decomp.h"

/* posts event 0x86, with bit 0x8000 in the event id set when the flag is nonzero */
GAME_FN(0x5747e0, CDECLCALL, uint32_t, Event_Post_Flag_5747e0, (uint32_t flag, uint32_t p2, uint32_t p3, uint32_t p4)) {
    uint32_t id = (flag != 0) ? 0x8086u : 0x0086u;
    return CALL_CDECL(0x5b9170, id, p2, p3, p4);
}
