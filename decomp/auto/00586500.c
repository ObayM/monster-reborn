#include "../decomp.h"

/* dispatches to one of two handlers based on bits 0x3000 of the word at offset 2 */
GAME_FN(0x586500, CDECLCALL, uint32_t, sub_586500, (uint32_t param_1, uint32_t param_2)) {
    if (((*(uint16_t *)(param_1 + 2)) & 0x3000) == 0x1000) {
        return CALL_CDECL(0x583f40, param_1, param_2);
    }
    return CALL_CDECL(0x584500, param_1, param_2);
}
