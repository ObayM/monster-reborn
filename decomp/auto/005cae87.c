#include "../decomp.h"

/* the C runtime's __endstdio */
GAME_FN(0x5cae87, CDECLCALL, uint32_t, Stdio_End, (void)) {
    uint32_t flushed = CALL(Crt_FlushAll);
    if (!Crt_ExitFlag) return flushed;
    guest_shift(4);   /* a jmp */
    return CALL(CRT_FcloseAll);
}
