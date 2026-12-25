#include "../decomp.h"

/* calls Grave_ToDeck with two bitfield values and keeps only the upper 16 bits of its result */
GAME_FN(0x585ae0, CDECLCALL, uint32_t, sub_585ae0, (const uint8_t *obj)) {
    uint32_t arg1 = (uint32_t)obj[2] & 1u;
    uint32_t arg2 = ((uint32_t)*(const uint16_t *)(obj + 4) >> 5) & 0xffu;
    uint32_t result = CALL(Grave_ToDeck, arg1, arg2, 1u);
    return result & 0xffff0000u;
}
