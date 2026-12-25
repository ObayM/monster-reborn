#include "../decomp.h"

GAME_FN(0x5be830, CDECLCALL, uint32_t, Trunk_AddCard, (uint32_t card)) {
    CALL(Trunk_BeforeAdd, card);

    uint16_t *slot = (uint16_t *)ADDR(Trunk_Cards) + (card & 0xffff);
    uint16_t entry = *slot;

    if ((entry & 0xff) != 0xff) {
        *slot = (entry & 0xff00) | ((entry + 1) & 0xff);
        Trunk_AddedCount++;
    }
    return entry;
}
