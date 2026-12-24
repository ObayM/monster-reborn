#include "../decomp.h"

/* posts an event whose id has the 0x8000 high bit set when the first argument is nonzero */
GAME_FN(0x574960, CDECLCALL, uint32_t, Event_PostFlag_574960, (uint32_t p1, uint32_t p2, uint32_t p3)) {
    uint32_t id = (p1 != 0) ? 0x804d : 0x4d;
    uint32_t w = ((p3 & 0xff) << 8) | (p2 & 0xff);
    return CALL_CDECL(0x5b9170, id, w, 0, 0);
}
