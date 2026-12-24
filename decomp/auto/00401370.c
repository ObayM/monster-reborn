#include "../decomp.h"

/* switches off entries that are older than the time limit at 0x27c */
GAME_FN(0x401370, THISCALL, uint32_t, DropOld_401370, (uint8_t *self))
{
    CALL_STD(GAME_VAR(uint32_t, 0x5da1fc), self + 8);
    uint32_t now = CALL_STD(GAME_VAR(uint32_t, 0x5da330));
    for (uint8_t *n = FIELD(uint8_t *, self, 0x26c); n != self + 0x254; n = FIELD(uint8_t *, n, 0x18)) if (FIELD(uint32_t, n, 0x10) && FIELD(uint32_t, n, 0xc) < now - FIELD(uint32_t, self, 0x27c)) { FIELD(uint32_t, n, 0x10) = 0; FIELD(uint32_t, self, 0x270) = 1; }; CALL_STD(GAME_VAR(uint32_t, 0x5da1f8), self + 8);
    return 0;
}
