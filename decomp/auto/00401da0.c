#include "../decomp.h"

/* calls two initialization helpers in sequence, tail-calling the second */
GAME_FN(0x401da0, CDECLCALL, uint32_t, sub_401da0, (void)) {
    CALL_CDECL(0x401db0);
    return CALL_CDECL(0x401dc0);
}
