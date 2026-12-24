#include "../decomp.h"

/* registers the handler at 0x548130 via the runtime registration routine */
GAME_FN(0x548120, CDECLCALL, uint32_t, sub_548120, (void)) {
    return CALL_CDECL(0x5c387c, 0x548130);
}
