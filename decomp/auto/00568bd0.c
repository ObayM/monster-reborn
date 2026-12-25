#include "../decomp.h"

/* cards that can only be special summoned need to have been once */
GAME_FN(0x568bd0, CDECLCALL, uint32_t, Card_CanBeRevived, (uint32_t *param_1)) {
    uint32_t word = (uint32_t)(*(uint16_t *)param_1);
    if (CALL(Card_IsSpecialSummonOnly, word & 0xfff) != 0) {
        return (*param_1 >> 0xe) & 1;
    }
    return 1;
}
