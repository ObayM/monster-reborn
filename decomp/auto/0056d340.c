#include "../decomp.h"

GAME_FN(0x56d340, CDECLCALL, int32_t, Hand_FindKind, (uint32_t player, uint32_t id)) {
    uint32_t p = player & 1;
    uint32_t base = p * 0xd44;
    int32_t i = 0;
    if ((uint8_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + base) == 0)
        return -1;
    uint32_t addr = ADDR(Player_Hand) + base;
    do {
        uint16_t entry = GAME_VAR(uint16_t, addr);
        uint16_t r = (uint16_t)CALL(Card_Kind, (uint32_t)(entry & 0xfff));
        if (r == (uint16_t)id)
            return i;
        i++;
        addr += 4;
    } while (i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + base));
    return -1;
}
