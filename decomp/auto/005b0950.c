#include "../decomp.h"

GAME_FN(0x5b0950, CDECLCALL, uint32_t, Cpu_RestoreField, (uint32_t p)) {
    uint32_t off = (p & 1) * 0xd44;
    uint16_t dx = GAME_VAR(uint16_t, 0xa579ae);
    uint16_t cx = FIELD(uint16_t, ADDR(Player_Attacked), off);
    FIELD(uint16_t, ADDR(Player_Attackers), off) = dx;
    GAME_VAR(uint16_t, 0xa579ac) = cx;
    cx = GAME_VAR(uint16_t, 0xa579b0);
    FIELD(uint16_t, ADDR(Player_Attacked), off) = cx;
    CALL(MemCopy, 0xa55d74, 0xa579b4, 0x2d0);
    return CALL(MemCopy, 0xa56ab8, 0xa57c84, 0x2d0);
}
