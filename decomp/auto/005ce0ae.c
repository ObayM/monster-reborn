#include "../decomp.h"

/* CRT: leave the critical section of a file descriptor's ioinfo entry */
GAME_FN(0x5ce0ae, CDECLCALL, uint32_t, CRT_LeaveLock, (uint32_t idx)) {
    uint32_t table = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)idx >> 5) * 4);
    return WIN32(LeaveCriticalSection, table + (idx & 0x1f) * 0x24 + 0xc);
}
