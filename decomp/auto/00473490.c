#include "../decomp.h"

/* registers the callback at 0x4734a0 with the runtime routine at 0x5c387c */
GAME_FN(0x473490, CDECLCALL, uint32_t, sub_473490, (void)) {
    return CALL_CDECL(0x5c387c, 0x4734a0);
}
