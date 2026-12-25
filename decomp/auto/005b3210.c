#include "../decomp.h"

/* Checks a differing flag bit and a 16-bit lookup result in the range 2..4 */
GAME_FN(0x5b3210, CDECLCALL, uint32_t, sub_5b3210, (uint32_t param_1, uint32_t param_2)) {
    if ((param_2 != 0) &&
        (((*(uint8_t *)(param_1 + 2) ^ *(uint8_t *)(param_2 + 2)) & 1) != 0)) {
        uint32_t arg = (param_2 & 0xffff0000u) | (uint32_t)*(uint16_t *)param_2;
        uint32_t value = CALL(Card_SpellIcon, arg) & 0xffffu;

        if (value >= 2 && value <= 4) {
            return 1;
        }
    }
    return 0;
}
