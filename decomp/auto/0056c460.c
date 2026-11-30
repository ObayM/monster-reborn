#include "../decomp.h"

/* checks whether a card slot holds a card with id 0x52e/0x531 and passes the 0x14d and 0x56b440 checks; returns 1 if so */
GAME_FN(0x56c460, CDECLCALL, uint32_t, sub_56c460_56c460, (uint32_t side, int32_t idx)) {
    uint32_t p = side & 1;
    uint32_t addr = 0xa55d74 + p * 0xd44 + (uint32_t)idx * 0x90;
    uint32_t card = GAME_VAR(uint16_t, addr) & 0xfff;
    if ((uint16_t)card == 0) return 0;
    uint32_t id = CALL_CDECL(0x4022e0, card) & 0xffff;
    if (id != 0x52e && id != 0x531) return 0;
    if (CALL_CDECL(0x56b220, 0x14d) == 0) return 0;
    if (idx >= 5) return 0;
    if ((GAME_VAR(uint8_t, addr + 6) & 2) == 0) return 0;
    uint32_t v = GAME_VAR(uint32_t, addr);
    uint32_t arg = ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2;
    if (CALL_CDECL(0x56b440, card & 0xffff, arg) != 0) return 0;
    return 1;
}
