#include "../decomp.h"

/* find index of the card in a player's list whose id (low 12 bits of entry) matches the given id; -1 if none */
GAME_FN(0x56d340, CDECLCALL, int32_t, Player_FindCardById_56d340, (uint32_t player, uint32_t id)) {
    uint32_t p = player & 1;
    uint32_t base = p * 0xd44;
    int32_t i = 0;
    if ((uint8_t)GAME_VAR(uint8_t, 0xa55d68 + base) == 0)
        return -1;
    uint32_t addr = 0xa56434 + base;
    do {
        uint16_t entry = GAME_VAR(uint16_t, addr);
        uint16_t r = (uint16_t)CALL_CDECL(0x4022e0, (uint32_t)(entry & 0xfff));
        if (r == (uint16_t)id)
            return i;
        i++;
        addr += 4;
    } while (i < (int32_t)GAME_VAR(uint8_t, 0xa55d68 + base));
    return -1;
}
