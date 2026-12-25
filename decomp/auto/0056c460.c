#include "../decomp.h"

/* The Legendary Fisherman and Aquabizarre under Umi */
GAME_FN(0x56c460, CDECLCALL, uint32_t, Monster_IgnoresSpells, (uint32_t side, int32_t idx)) {
    uint32_t p = side & 1;
    uint32_t addr = ADDR(Place_Card) + p * 0xd44 + (uint32_t)idx * 0x90;
    uint32_t card = GAME_VAR(uint16_t, addr) & 0xfff;
    if ((uint16_t)card == 0) return 0;
    uint32_t id = CALL(Card_Kind, card) & 0xffff;
    if (id != 0x52e && id != 0x531) return 0;
    if (CALL(Terrain_Is, 0x14d) == 0) return 0;
    if (idx >= 5) return 0;
    if ((GAME_VAR(uint8_t, addr + 6) & 2) == 0) return 0;
    uint32_t v = GAME_VAR(uint32_t, addr);
    uint32_t arg = ((v >> 12) & 1) + ((v >> 24) & 0x7f) * 2;
    if (CALL(Card_IsProhibited, card & 0xffff, arg) != 0) return 0;
    return 1;
}
