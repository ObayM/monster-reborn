#include "../decomp.h"

/* checks a flag byte and queries game state when the third argument is zero */
GAME_FN(0x57f490, CDECLCALL, uint32_t, sub_57f490, (uint8_t *param1, uint32_t param2, uint32_t param3)) {
    int32_t result;

    if (param3 != 0) {
        return 0;
    }

    result = (int32_t)CALL(Field_CountTributes, (uint32_t)(param1[2] & 1), 0xffffffffu);
    return result > 0 ? 1u : 0u;
}
