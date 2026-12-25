#include "../decomp.h"

/* checks a condition on an object and, if it passes, whether the opposing-side player has available slots */
GAME_FN(0x5b4df0, CDECLCALL, uint32_t, sub_5b4df0, (uint32_t param_1, uint32_t param_2)) {
    if (CALL(sub_5b4890, param_1, param_2) != 0) {
        uint32_t side = 1 - (*(uint8_t *)(param_1 + 2) & 1);
        if ((int32_t)CALL(Field_CountMonstersIf, side, 0, 1) > 0) {
            return 1;
        }
    }
    return 0;
}
