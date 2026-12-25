#include "../types/duel.h"

/* what Relinquished holds: the spot of the monster behind its LINK_ABSORBED link, 0xffff if there is none */
GAME_FN(0x56d560, CDECLCALL, uint32_t, Place_FindAbsorbed, (uint32_t player, uint32_t place)) {
    uint32_t owner = player & 1;
    uint32_t base = place * 0x90 + owner * 0xd44;
    int32_t count = (int32_t)*(volatile uint16_t *)(base + ADDR(Place_LinkCount));

    if (count > 0) {
        uint32_t link = base + ADDR(Place_LinkKind);
        int32_t i = 0;
        do {
            uint8_t kind = *(volatile uint8_t *)link;
            uint16_t from = *(volatile uint16_t *)(link - 0x40);
            if ((kind & 0xf) == LINK_ABSORBED) {
                return (base & 0xffff0000) | (uint32_t)from;
            }
            ++i;
            link += 2;
        } while (i < count);
    }
    return (base & 0xffff0000) | 0xffff;
}
