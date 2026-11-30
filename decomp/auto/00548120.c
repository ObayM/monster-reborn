#include "../decomp.h"

/* registers the handler at 0x548130 via the runtime registration routine */
GAME_FN(0x548120, CDECLCALL, void, sub_548120, (void)) {
    CALL_CDECL(0x5c387c, 0x548130);
}
