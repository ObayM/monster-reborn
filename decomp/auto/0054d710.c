#include "../decomp.h"

/* calls sub_54d720, then tail-calls sub_54d730 */
GAME_FN(0x54d710, CDECLCALL, uint32_t, sub_54d710, (void)) {
    CALL_CDECL(0x54d720);
    return CALL_CDECL(0x54d730);
}
