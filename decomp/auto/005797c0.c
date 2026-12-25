#include "../decomp.h"

GAME_FN(0x5797c0, CDECLCALL, uint32_t, Player_DropMark, (uint32_t player, uint32_t from, uint32_t value)) {
    return CALL(Place_PostMarkDrop, player, 0xb, from, value);
}
