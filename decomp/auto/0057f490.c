#include "../decomp.h"

GAME_FN(0x57f490, CDECLCALL, uint32_t, CanUse_ByTributing, (uint8_t *param1, uint32_t param2, uint32_t param3)) {
    int32_t result;

    if (param3 != 0) {
        return 0;
    }

    result = (int32_t)CALL(Field_CountTributes, (uint32_t)(param1[2] & 1), 0xffffffffu);
    return result > 0 ? 1u : 0u;
}
