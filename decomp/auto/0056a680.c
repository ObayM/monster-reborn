#include "../decomp.h"

GAME_FN(0x56a680, CDECLCALL, uint32_t, Place_MoveToHand, (uint32_t param_1, uint32_t param_2)) {
    uint32_t *entry = (uint32_t *)(ADDR(Place_Card) + param_2 * 0x24 * 4 + (param_1 & 1) * 0x351 * 4);
    uint32_t field = *(uint16_t *)entry & 0xfff;

    if (CALL(Card_IsFusion, field) == 0) {
        uint32_t side = (*entry >> 12) & 1;
        CALL(Hand_AddCard, side, entry);
    } else {
        uint32_t side = (*entry >> 12) & 1;
        CALL(Fusion_AddCard, side, entry);
    }

    CALL(Place_DropLinks, param_1, param_2);
    return CALL(Place_Clear, param_1, param_2);
}
