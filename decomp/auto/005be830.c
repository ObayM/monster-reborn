#include "../decomp.h"

GAME_FN(0x5be830, CDECLCALL, uint32_t, Trunk_AddCard, (uint32_t param)) {
    uint16_t *table = &Trunk_Cards;
    uint32_t idx;
    uint16_t w;

    (void)CALL(Trunk_BeforeAdd, param);

    idx = param & 0xffff;
    w = table[idx];

    if ((w & 0xff) != 0xff) {
        uint32_t delta = (uint32_t)w + 1;
        delta ^= (w & 0xff);
        delta &= 0xff;
        delta ^= (uint32_t)w;
        table[idx] = (uint16_t)delta;
        Trunk_AddedCount = (uint16_t)(Trunk_AddedCount + 1);
    }

    return (uint32_t)w;
}
