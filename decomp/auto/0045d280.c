#include "../decomp.h"

/* calls one function, then tail-jumps to another */
GAME_FN(0x45d280, CDECLCALL, uint32_t, sub_45d280, (void)) {
    CALL_CDECL(0x45d290);
    return CALL_CDECL(0x45d2b0);
}
