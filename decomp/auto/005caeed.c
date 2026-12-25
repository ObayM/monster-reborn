#include "../decomp.h"

/* CRT _unlock: leave the per-FILE critical section (or the lock table entry for stdio streams) */
GAME_FN(0x5caeed, CDECLCALL, void, CRT_UnlockFile, (uint32_t p)) {
    if (p >= 0x5f1c18 && p <= 0x5f1e78) {
        CALL(LeaveCriticalSectionByIndex_5c64cf, ((int32_t)(p - 0x5f1c18) >> 5) + 0x1c);
        return;
    }
    WIN32(LeaveCriticalSection, p + 0x20);
}
