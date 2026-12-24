#include "../decomp.h"

/* calls a handler with a flag from offset +2 of an object, always returns 1 */
GAME_FN(0x57ddf0, CDECLCALL, uint32_t, sub_57ddf0_57ddf0, (uint8_t *obj)) {
    uint32_t flag = *(uint8_t *)(obj + 2) & 1;
    CALL_CDECL(0x5bcea0, flag, 2);
    return 1;
}
