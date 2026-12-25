#include "../decomp.h"

GAME_FN(0x5be880, CDECLCALL, void, Trunk_AddUpTo, (uint32_t card, uint32_t count)) {
    uint16_t wanted = (uint16_t)count;

    CALL(Trunk_BeforeAdd, card);

    uint16_t *slot = (uint16_t *)ADDR(Trunk_Cards) + (card & 0xffff);
    while ((*slot & 0xff) < wanted) {
        *slot = (*slot & 0xff00) | ((*slot + 1) & 0xff);
        Trunk_AddedCount++;
    }
}
