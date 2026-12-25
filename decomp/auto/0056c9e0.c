#include "../decomp.h"

/* Moves the grave card with the given serial number to the top of the pile: it is swapped with the
 * free slot past the last card, then the cards behind its old place shift down over the gap. */
GAME_FN(0x56c9e0, CDECLCALL, void, Grave_BringSerialToTop, (uint32_t player, uint32_t serial)) {
    uint32_t side = player & 1;
    uint32_t base = side * 0x351;                       /* the grave of one player, in cards */
    uint8_t *countp = (uint8_t *)(ADDR(Player_GraveCount) + base * 4);

    uint32_t count = *countp;
    int32_t i = (int32_t)count - 1;
    if (i < 0)
        return;

    uint32_t key = serial & 0xffff;
    uint32_t *p = (uint32_t *)(ADDR(Player_Grave) + (base + (uint32_t)i) * 4);

    for (;;) {
        uint32_t word = *p;
        uint32_t found = ((word >> 0x0c) & 1) + (((word >> 0x18) & 0x7f) << 1);
        if (found == key)
            break;

        i--;
        p--;
        if (i < 0)
            return;
    }

    uint32_t *entry = (uint32_t *)(ADDR(Player_Grave) + (base + (uint32_t)i) * 4);
    uint32_t *last = (uint32_t *)(ADDR(Player_Grave) + (base + count) * 4);
    CALL(Card_Swap, entry, last);

    uint32_t newCount = *countp;
    int32_t j = i;
    if (j >= (int32_t)newCount)
        return;

    uint32_t *cur = entry;
    do {
        CALL(Card_Copy, cur, cur + 1);
        newCount = *countp;
        j++;
        cur++;
    } while (j < (int32_t)newCount);
}
