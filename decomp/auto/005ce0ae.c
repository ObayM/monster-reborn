#include "../decomp.h"

/* CRT: leave the critical section for file handle/lock index (ioinfo table entry) */
GAME_FN(0x5ce0ae, CDECLCALL, uint32_t, CRT_LeaveLock_5ce0ae, (uint32_t idx)) {
    uint32_t base = GAME_VAR(uint32_t, 0xa585c0 + (((int32_t)idx >> 5) * 4));
    return CALL_STD(GAME_VAR(uint32_t, 0x5da1f8), base + (idx & 0x1f) * 0x24 + 0xc);
}
