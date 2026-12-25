#include "../decomp.h"

GAME_FN(0x580780, CDECLCALL, uint32_t, CanUse_DrawCards, (const uint8_t *param)) {
    uint32_t id = CALL(Card_Kind, (uint32_t)*(const uint16_t *)param) & 0xffffu;
    uint32_t threshold;

    if (id == 0x3c8u) {
        threshold = 3;
    } else if (id == 0x3f2u) {
        threshold = 2;
    } else {
        threshold = 1;
    }

    uint16_t flags = *(const uint16_t *)(param + 2);
    uint32_t index = (((uint32_t)flags >> 14) & 1u) ^ ((uint32_t)flags & 1u);
    uint16_t value = GAME_VAR(uint16_t, ADDR(Player_HandCount) + index * 0xd44u);

    return ((int32_t)(value >> 8) >= (int32_t)threshold) ? 1u : 0u;
}
