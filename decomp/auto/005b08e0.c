#include "../decomp.h"

GAME_FN(0x5b08e0, CDECLCALL, uint32_t, Cpu_SaveField, (uint32_t idx)) {
    uint32_t off = (idx & 1) * 0xd44;
    uint16_t a = GAME_VAR(uint16_t, ADDR(Player_Attackers) + off);
    uint16_t b = GAME_VAR(uint16_t, ADDR(Player_Attacked) + off);
    GAME_VAR(uint16_t, 0xa579ae) = a;
    GAME_VAR(uint16_t, 0xa579b0) = b;
    CALL(MemCopy, 0xa579b4, 0xa55d74, 0x2d0);
    return CALL(MemCopy, 0xa57c84, 0xa56ab8, 0x2d0);
}
