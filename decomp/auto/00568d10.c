#include "../decomp.h"

GAME_FN(0x568d10, CDECLCALL, uint32_t, Fusion_AddCard, (uint32_t param_1, uint32_t param_2)) {
    uint32_t index = param_1 & 1u;
    uint16_t *slot = (uint16_t *)(ADDR(Player_GraveCount) + index * 0x0d44u);
    uint32_t word = *slot;
    uint32_t dest = ADDR(Player_Fusion) + index * 0x0d44u + (word >> 8) * 4u;

    CALL(Card_Copy, dest, param_2);

    word = *slot;
    *slot = (uint16_t)(((word & 0xff00u) + 0x100u) ^ (word & 0xffu));
    return word & 0xffu;
}
