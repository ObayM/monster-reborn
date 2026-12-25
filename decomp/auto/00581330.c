#include "../decomp.h"

GAME_FN(0x581330, CDECLCALL, uint32_t, CanUse_ShareThePain, (uint8_t *param)) {
    uint32_t selector = *(uint8_t *)(param + 2) & 1;
    if (CALL(Field_CountTributes, selector, 0xffffffffu) == 0)
        return 0;
    selector = *(uint8_t *)(param + 2) & 1;
    return CALL(Field_CountTributes, 1u - selector, 0xffffffffu) != 0;
}
