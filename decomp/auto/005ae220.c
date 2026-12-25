#include "../decomp.h"

GAME_FN(0x5ae220, CDECLCALL, uint32_t, Cpu_LikesFaceDown, (uint32_t card)) {
    if (CALL(Card_HasFlipEffect, card, 0xffffffff) != 0) {
        return 1;
    }
    uint32_t id = CALL(Card_Kind, card) & 0xffff;
    if ((int32_t)id > 0x4db) {
        if (id == 0x585) return 1;
        return 0;
    }
    if (id == 0x4db || id == 0x2df || id == 0x492) return 1;
    return 0;
}
