#include "../decomp.h"

/* forwards a call with argument 0x14d to sub_56b220 */
GAME_FN(0x582be0, CDECLCALL, uint32_t, sub_582be0_582be0, (void)) {
    return CALL_CDECL(0x56b220, 0x14d);
}
