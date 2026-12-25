#include "../decomp.h"

GAME_FN(0x56d2c0, CDECLCALL, int32_t, Hand_CountKind, (uint32_t player, int32_t id)) {
    uint32_t off = (player & 1) * 0xD44;
    int32_t count = 0;
    int32_t i = 0;
    if (GAME_VAR(uint8_t, ADDR(Player_HandCount) + off) == 0)
        return 0;
    uint32_t addr = ADDR(Player_Hand) + off;
    do {
        uint32_t v = GAME_VAR(uint16_t, addr) & 0xfff;
        uint32_t r = CALL(Card_Kind, v);
        if ((uint16_t)r == (uint16_t)id)
            count++;
        i++;
        addr += 4;
    } while (i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + off));
    return count;
}
