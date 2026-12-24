#include "../decomp.h"

/* runs two initialization/cleanup routines in sequence */
GAME_FN(0x4a69e0, CDECLCALL, uint32_t, sub_4a69e0, (void)) {
    CALL_CDECL(0x4a69f0);
    return CALL_CDECL(0x4a6a00);
}
