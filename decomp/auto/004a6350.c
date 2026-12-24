#include "../decomp.h"

/* calls an initializer then tail-calls another routine, forwarding its result */
GAME_FN(0x4a6350, CDECLCALL, uint32_t, sub_4a6350, (void)) {
    CALL_CDECL(0x4a6360);
    return CALL_CDECL(0x4a6370);
}
