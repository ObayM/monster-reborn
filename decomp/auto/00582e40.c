#include "../decomp.h"

GAME_FN(0x582e40, CDECLCALL, uint32_t, CanUse_ByTributingTwo, (uint32_t param)) {
    uint32_t idx = *(uint8_t *)(param + 2) & 1;
    int32_t r = (int32_t)CALL(Field_CountTributes, idx, 0xffffffffu);
    return r > 1;
}
