#include "../decomp.h"

/* calls sub_401e70, then tail-calls sub_401e80 */
GAME_FN(0x401e60, CDECLCALL, uint32_t, sub_401e60, (void)) {
    CALL_CDECL(0x401e70);
    return CALL_CDECL(0x401e80);
}
