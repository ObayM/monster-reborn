#include "../decomp.h"

GAME_FN(0x582d30, CDECLCALL, uint32_t, CanUse_CardOfSafeReturn, (uint8_t *ptr)) {
    uint16_t flags = *(uint16_t *)(ptr + 2);
    if ((flags & 0x3000u) == 0x1000u) {
        uint32_t idx = ((flags >> 14) & 1u) ^ (flags & 1u);
        if (*(uint8_t *)(ADDR(Player_DeckCount) + idx * 0xd44u) == 0) {
            return 0;
        }
    }
    return 1;
}
