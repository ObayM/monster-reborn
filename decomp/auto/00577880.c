#include "../decomp.h"

GAME_FN(0x577880, CDECLCALL, uint32_t, Place_DestroyBy, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t shift = ((param2 << 4) + param3) & 31u;
    uint32_t mask = 1u << shift;
    uint32_t value = CALL(Field_DestroyBy, param1, mask);
    return (value & mask) != 0 ? 1u : 0u;
}
