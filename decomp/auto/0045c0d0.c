#include "../decomp.h"

/* calls an init routine, then tail-calls the real handler */
GAME_FN(0x45c0d0, CDECLCALL, uint32_t, sub_45c0d0, (void)) {
    CALL_CDECL(0x45c0e0);
    return CALL_CDECL(0x45c100);
}
