#include "../types/duel.h"

/* whether the equip card lying at a place fits on the chosen target: builds the card's effect and asks the checker */
GAME_FN(0x56fc50, CDECLCALL, uint32_t, Place_EquipFits, (uint32_t player, uint32_t place, uint32_t target_spot, uint32_t target_serial)) {
    Effect effect;
    uint32_t card_word = PLACE_OF(player, place)->card.word;

    effect.id = card_word & 0xfff;
    effect.targets[0] = 0;
    effect.targets[1] = 0;
    effect.from = 0;
    effect.flags = 0;
    effect.targets[2] = 0;
    effect.targets[3] = 0;
    effect.targets[4] = 0;
    effect.value = 0;

    effect.from = (player & 1) | (place & 0x1f) << 1;

    /* the card's serial number, as the effect records it */
    effect.flags ^= (uint16_t)(Card_Serial(card_word) << 5 & 0x1fe0);

    uint32_t target = (target_serial & 0xff) << 8 | (target_spot & 0xff);
    if ((uint16_t)CALL(Place_KindOfOwnLink, player, place) != LINK_ABSORBED) {
        return CALL(Equip_FitsMonster, &effect, target);
    }
    return CALL(Target_FreeRelinquished, &effect, target);
}
