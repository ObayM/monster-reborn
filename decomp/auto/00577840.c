#include "../decomp.h"

GAME_FN(0x577840, CDECLCALL, uint32_t, Place_Destroy, (uint32_t param1, uint32_t param2, uint32_t param3, uint32_t param4)) {
    uint32_t bit = 1u << (((param1 << 4) + param2) & 31u);
    uint32_t r = CALL(Field_Destroy, param1 ^ param3, param4, bit);
    return (r & bit) ? 1u : 0u;
}
