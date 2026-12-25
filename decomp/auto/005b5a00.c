#include "../decomp.h"

GAME_FN(0x5b5a00, CDECLCALL, uint32_t, Cpu_WantsMetalmorph, (uint32_t obj)) {
    uint32_t bit = *(uint8_t *)(obj + 2) & 1;
    uint32_t result = CALL(Field_CountActive, bit, 0x51);
    return ((int32_t)result > 0) ? 1u : 0u;
}
