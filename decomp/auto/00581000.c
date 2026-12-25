#include "../decomp.h"

GAME_FN(0x581000, CDECLCALL, uint32_t, CanUse_IfOpponentHasHand, (const uint8_t *param)) {
    uint32_t bit = param[2] & 1;
    uint32_t idx = (0xffffffffu - bit) & 1;
    uint8_t value = ((const uint8_t *)0xa55d68)[idx * 849u * 4u];
    return value != 0;
}
