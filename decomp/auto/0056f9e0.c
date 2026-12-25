#include "../types/duel.h"

/* a monster's attribute; an equip link from Scroll of Bewitchment replaces it */
GAME_FN(0x56f9e0, CDECLCALL, uint32_t, Monster_Attribute, (uint32_t player, int32_t place)) {
    Place *here = PLACE_OF(player, place);
    uint32_t card_id = here->card.id;
    uint32_t ignores = CALL(Monster_IgnoresSpells, player, place);
    uint32_t attribute;

    if (card_id == 0)
        return ignores & 0xffff0000;

    attribute = CALL(Card_Attribute, card_id);
    if (place < 5 && here->face_up) {
        /* link - 0x40 in the original is the link_from entry belonging to a Link */
        for (uint32_t i = 0; i < here->link_count; i++) {
            uint16_t from = here->link_from[i];
            Place *equip = PLACE_OF(from & 1, (from >> 8) & 0xff);
            if (here->links[i].type == LINK_EQUIP
                && equip->card.id != 0
                && !equip->negated
                && (DUEL.flags & (1 << DUEL_FLAG_NO_EQUIPS_TODAY)) == 0
                && (DUEL.flags & (1 << DUEL_FLAG_NO_EQUIPS)) == 0
                && (ignores == 0 || (uint16_t)CALL(Card_Type, equip->card.id) == TYPE_TRAP)
                && (uint16_t)CALL(Card_Kind, equip->card.id) == KIND_SCROLL_OF_BEWITCHMENT) {
                attribute = (attribute & 0xffff0000) | equip->value;
            }
        }
    }
    return attribute;
}
