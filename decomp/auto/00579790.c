#include "../decomp.h"

GAME_FN(0x579790, CDECLCALL, uint32_t, Player_AddMark, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t flags = (a & 0xff) | 0xb00;
    return CALL(Event_AddLink, a, b, flags, c);
}
