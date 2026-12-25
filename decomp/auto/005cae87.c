#include "../decomp.h"

/* the C runtime's __endstdio */
GAME_FN(0x5cae87, CDECLCALL, uint32_t, EndStdio_5cae87, (void)) {
    uint32_t flushed = CALL(FlushAllFiles_5cb0d4);
    if (!GAME_VAR(uint8_t, 0xa539c8)) return flushed;
    guest_shift(4);   /* a jmp */
    return CALL(FcloseAll_5cdd6e);
}
