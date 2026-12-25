#include "../decomp.h"

/* returns whether a bitfield-packed lookup value in the object's word at +2 is positive */
GAME_FN(0x57f4c0, CDECLCALL, uint32_t, sub_57f4c0, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    if (param_3 != 0) {
        return 0;
    }
    uint16_t w = *(uint16_t *)(param_1 + 2);
    uint32_t a = (uint32_t)w & 1;
    uint32_t b = ((((uint32_t)w >> 1) & 0x1f) << 8) | ((uint32_t)w & 1);
    int32_t r = (int32_t)CALL(Field_CountTributes, a, b);
    return (r > 0) ? 1u : 0u;
}
