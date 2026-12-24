#include "../decomp.h"

/* forwards two arguments and a constant data pointer to 0x5cd173 */
GAME_FN(0x5cd2f5, CDECLCALL, uint32_t, sub_5cd2f5, (uint32_t param_1, uint32_t param_2)) {
    return CALL_CDECL(0x5cd173, param_1, param_2, 0x5f1ff8);
}
