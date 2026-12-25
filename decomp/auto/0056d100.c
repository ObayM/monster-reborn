#include "../decomp.h"

GAME_FN(0x56d100, CDECLCALL, int32_t, Hand_FindCard, (uint32_t index, uint32_t *key)) {
    uint32_t esi = (index & 1) * 0xd44u;
    uint32_t i;
    uint32_t *p;

    if (*(uint8_t *)(ADDR(Player_HandCount) + esi) == 0)
        return -1;
    p = (uint32_t *)(ADDR(Player_Hand) + esi);
    for (i = 0; ; i++) {
        uint32_t r = CALL(Duel_GetVersion);
        uint32_t match;
        uint32_t count;

        if ((int32_t)r <= 1000) {
            match = (((*p ^ *key) & 0xfffu) == 0);
        } else {
            match = (*p == *key);
        }
        if (match)
            return (int32_t)i;
        count = *(uint8_t *)(ADDR(Player_HandCount) + esi);
        p++;
        if (!((int32_t)(i + 1) < (int32_t)count))
            return -1;
    }
}
