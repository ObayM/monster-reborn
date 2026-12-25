#include "../decomp.h"

/* the player can use its effect from the hand */
GAME_FN(0x5682d0, CDECLCALL, uint32_t, Card_HasHandEffect, (uint32_t idx)) {
    uint32_t id = CALL(Card_Kind, idx) & 0xffff;
    if ((int32_t)id > 0x1a8) {
        return id == 0x76d;
    }
    if (id == 0x1a8 || id == 0x39 || id == 0x47) {
        return 1;
    }
    return 0;
}
