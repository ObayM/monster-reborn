#include "../decomp.h"

GAME_FN(0x57d8b0, CDECLCALL, uint32_t, Cost_Inspection, (uint16_t *card)) {
    uint32_t flags = card[1];
    if ((flags & 0x3000) == 0x1000) {
        uint32_t value = CALL(Card_LifeCost, flags & 1, (uint32_t)card[0]);
        CALL(Player_PayLife, (uint32_t)(card[1] & 1), value);
    }
    return 1;
}
