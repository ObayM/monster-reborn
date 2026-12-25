#include "../decomp.h"

/* in a player's hand, limited cards first */
GAME_FN(0x5b0420, CDECLCALL, int32_t, Cpu_FindGoodCard, (uint32_t slot))
{
    uint32_t sel = slot & 1u;
    uint32_t base = sel * 0xd44u;
    const uint8_t *cntp = (const uint8_t *)(ADDR(Player_HandCount) + base);
    const uint16_t *ep = (const uint16_t *)(ADDR(Player_Hand) + base);
    const uint16_t *tp;
    int32_t i;
    uint16_t w;
    int32_t r;

    if (*cntp != 0) {
        i = 0;
        do {
            w = ep[i * 2];
            r = (int32_t)CALL(Card_GetLimit, (uint32_t)(w & 0xfffu));
            if (r < 3)
                return i;
            i++;
        } while (i < (int32_t)(uint32_t)*cntp);
    }

    tp = (const uint16_t *)ADDR(Cpu_GoodCards);
    do {
        i = 0;
        if (*cntp != 0) {
            do {
                w = ep[i * 2];
                r = (int32_t)CALL(Card_Kind, (uint32_t)(w & 0xfffu));
                if ((uint16_t)r == *tp)
                    return i;
                i++;
            } while (i < (int32_t)(uint32_t)*cntp);
        }
        tp++;
    } while (tp < (const uint16_t *)0x5efb4e);

    return -1;
}
