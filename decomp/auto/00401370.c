#include "../decomp.h"

/* switches off entries that are older than the time limit at 0x27c */
GAME_FN(0x401370, THISCALL, uint32_t, Session_DropOldHosts, (uint8_t *self))
{
    WIN32(EnterCriticalSection, self + 8);
    uint32_t now = WIN32(timeGetTime);
    for (uint8_t *n = FIELD(uint8_t *, self, 0x26c); n != self + 0x254; n = FIELD(uint8_t *, n, 0x18)) if (FIELD(uint32_t, n, 0x10) && FIELD(uint32_t, n, 0xc) < now - FIELD(uint32_t, self, 0x27c)) { FIELD(uint32_t, n, 0x10) = 0; FIELD(uint32_t, self, 0x270) = 1; }; WIN32(LeaveCriticalSection, self + 8);
    return 0;
}
