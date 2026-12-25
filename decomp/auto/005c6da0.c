#include "../decomp.h"

/* sets up a fresh per-thread data block: the shared atexit callback and a state flag */
GAME_FN(0x5c6da0, CDECLCALL, void, Crt_InitPtd, (uint32_t ptd)) {
    FIELD(uint32_t, ptd, 0x50) = ADDR(Crt_DefaultXcptCode);
    FIELD(uint32_t, ptd, 0x14) = 1;
}
