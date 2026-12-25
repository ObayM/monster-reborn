#include "../decomp.h"

GAME_FN(0x5797c0, CDECLCALL, uint32_t, Player_DropMark, (uint32_t a1, uint32_t a2, uint32_t a3)) {
    return CALL(Place_PostMarkDrop, a1, 0xb, a2, a3);
}
