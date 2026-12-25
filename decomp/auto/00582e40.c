#include "../decomp.h"

/* checks whether the indexed lookup for the unit's flag returns more than 1 */
GAME_FN(0x582e40, CDECLCALL, uint32_t, sub_582e40, (uint32_t param)) {
    uint32_t idx = *(uint8_t *)(param + 2) & 1;
    int32_t r = (int32_t)CALL(Field_CountTributes, idx, 0xffffffffu);
    return r > 1;
}
