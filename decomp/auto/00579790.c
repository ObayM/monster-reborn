#include "../decomp.h"

GAME_FN(0x579790, CDECLCALL, uint32_t, Player_AddMark, (uint32_t player, uint32_t from, uint32_t value)) {
    uint32_t flags = (player & 0xff) | 0xb00;
    return CALL(Event_AddLink, player, from, flags, value);
}
