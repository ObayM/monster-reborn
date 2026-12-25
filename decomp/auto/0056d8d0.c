#include "../types/duel.h"

/* how many cards of this kind work on the card in this place: those linked to it by an equip,
 * a target link, a while-face-up link or a field link, leaving out negated ones */
GAME_FN(0x56d8d0, CDECLCALL, uint32_t, Place_CountAttachedBy,
        (uint32_t player, uint32_t place, uint32_t kind, uint32_t match_card))
{
    uint32_t count = 0;
    uint32_t type = CALL(Card_Type, CALL(Card_FromKind, kind));

    if ((uint16_t)type == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;

    uint32_t region = place * 0x90 + (player & 1) * 0xd44;
    for (uint32_t i = 0; i < *(uint16_t *)(ADDR(Place_LinkCount) + region); i++) {
        uint8_t link_kind = *(uint8_t *)(ADDR(Place_LinkKind) + region + i * 2) & 0xf;
        if (link_kind == LINK_EQUIP || link_kind == LINK_TARGET || link_kind == LINK_WHILE_OUT
                || link_kind == 7 || link_kind == LINK_FIELD) {
            uint16_t from = *(uint16_t *)(ADDR(Place_LinkFrom) + region + i * 2);
            uint32_t from_card = from & 0xff;
            uint32_t source = (from >> 8) * 0x90 + (from_card & 1) * 0xd44;
            uint32_t id = *(uint16_t *)(ADDR(Place_Card) + source) & 0xfff;
            if (from_card == match_card
                    && (*(uint8_t *)(ADDR(Place_State) + source) & (1 << PLACE_FLAG_NEGATED)) == 0) {
                uint32_t source_kind = CALL(Card_Kind, id);
                if ((uint16_t)source_kind == (uint16_t)kind)
                    count++;
            }
        }
    }
    return count;
}
