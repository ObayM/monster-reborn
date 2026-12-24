#include "../decomp.h"

/* builds a temporary 12-byte object from a value and passes it to another routine */
GAME_FN(0x5cd30b, CDECLCALL, uint32_t, sub_5cd30b, (uint32_t param_1, uint32_t param_2)) {
    uint32_t local[3];
    CALL_CDECL(0x5cea18, (uint32_t)local, (uint32_t)&param_2, param_2, 0, 0, 0, 0);
    return CALL_CDECL(0x5cd2df, (uint32_t)local, param_1);
}
