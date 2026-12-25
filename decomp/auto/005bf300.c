#include "../decomp.h"

GAME_FN(0x5bf300, CDECLCALL, uint32_t, Cursor_FindNearest,
        (uint32_t player, uint32_t place, uint32_t index, uint32_t to_player, uint32_t to_place)) {
    return CALL(Pointer_FindNearest, Duel_Pointer, player, place, index, to_player, to_place);
}
