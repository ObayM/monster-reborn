#include "../decomp.h"

/* dispatches on a word field, either setting a flag or resolving an id and applying it */
GAME_FN(0x57ce10, CDECLCALL, uint32_t, sub_57ce10, (uint8_t *param_1)) {
    uint16_t word = *(uint16_t *)(param_1 + 2);

    if ((word & 0x3000) != 0x2000) {
        CALL(Place_Tribute, (uint32_t)(word & 1), (uint32_t)((word >> 1) & 0x1f));
        return 1;
    }

    {
        uint32_t card_id = CALL(Card_Kind, (uint32_t)*(uint16_t *)param_1);
        uint32_t selector = (uint32_t)(*(uint8_t *)(param_1 + 2) & 1);
        CALL(Player_DropMark, selector, card_id & 0xffff, 0);
    }
    return 1;
}
