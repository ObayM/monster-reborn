#include "../decomp.h"

/* checks a 16-bit field: if the low 12 bits resolve via Card_IsSpecialSummonOnly, returns bit 14 of the dword; else 1 */
GAME_FN(0x568bd0, CDECLCALL, uint32_t, sub_568bd0, (uint32_t *param_1)) {
    uint32_t word = (uint32_t)(*(uint16_t *)param_1);
    if (CALL(Card_IsSpecialSummonOnly, word & 0xfff) != 0) {
        return (*param_1 >> 0xe) & 1;
    }
    return 1;
}
