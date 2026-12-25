#include "../types/duel.h"

/* whether the equip card lying at a place fits on the chosen target: builds the card's effect and asks the checker */
GAME_FN(0x56fc50, CDECLCALL, uint32_t, Place_EquipFits, (uint32_t player, uint32_t place, uint32_t target_spot, uint32_t target_serial)) {
    uint32_t effect[5];
    uint32_t spot = place * 0x24 + (player & 1) * 0x351;
    uint32_t card_word = FIELD(uint32_t, (void *)ADDR(Place_Card), spot * 4);

    FIELD(uint16_t, effect, 0x00) = (uint16_t)(card_word & 0xfff);
    FIELD(uint32_t, effect, 0x06) = 0;
    FIELD(uint32_t, effect, 0x02) = 0;
    FIELD(uint32_t, effect, 0x0a) = 0;
    FIELD(uint32_t, effect, 0x0e) = 0;
    FIELD(uint16_t, effect, 0x12) = 0;

    FIELD(uint16_t, effect, 0x02) = (uint16_t)((player & 1) | ((place & 0x1f) << 1));

    /* the card's serial number, as the effect records it */
    uint32_t serial = (((card_word >> 12) & 1) + 2 * ((card_word >> 24) & 0x7f)) << 5 & 0x1fe0;
    FIELD(uint16_t, effect, 0x04) = (uint16_t)(FIELD(uint16_t, effect, 0x04) ^ (uint16_t)serial);

    uint32_t kind = CALL(Place_KindOfOwnLink, player, place);
    uint32_t target = (target_serial & 0xff) << 8 | (target_spot & 0xff);
    if ((uint16_t)kind != LINK_ABSORBED) {
        return CALL(Equip_FitsMonster, effect, target);
    }
    return CALL(Target_FreeRelinquished, effect, target);
}
