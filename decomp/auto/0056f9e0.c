#include "../types/duel.h"

/* a monster's attribute; an equip link from Scroll of Bewitchment replaces it */
GAME_FN(0x56f9e0, CDECLCALL, uint32_t, Monster_Attribute, (uint32_t player, int32_t place)) {
    uint32_t side = player & 1;
    uint32_t base = (uint32_t)place * 0x90 + side * 0xd44;
    uint32_t card_id = *(uint16_t *)(ADDR(Place_Card) + base) & 0xfff;
    uint32_t ignores = CALL(Monster_IgnoresSpells, player, place);
    uint32_t attribute;

    if ((uint16_t)card_id == 0)
        return ignores & 0xffff0000;

    attribute = CALL(Card_Attribute, card_id);
    if (place < 5 && (*(uint8_t *)(ADDR(Place_Flags) + base) & 2) != 0) {
        if (*(uint16_t *)(ADDR(Place_LinkCount) + base) != 0) {
            /* link walks the Link entries, link - 0x40 is the matching link_from entry */
            uint8_t *link = (uint8_t *)(ADDR(Place_LinkKind) + base);
            int32_t i = 0;
            do {
                uint16_t from = *(uint16_t *)(link - 0x40);
                uint32_t source_player = from & 1;
                uint32_t source_place = (from >> 8) & 0xff;
                uint32_t source_base = source_player * 0xd44 + source_place * 0x90;
                if ((*link & 0xf) == LINK_EQUIP
                    && (*(uint32_t *)(ADDR(Place_Card) + source_base) & 0xfff) != 0
                    && (*(uint8_t *)(ADDR(Place_State) + source_base) & (1 << PLACE_FLAG_NEGATED)) == 0
                    && (DUEL.flags & (1 << DUEL_FLAG_NO_EQUIPS_TODAY)) == 0
                    && (DUEL.flags & (1 << DUEL_FLAG_NO_EQUIPS)) == 0
                    && (ignores == 0
                        || (uint16_t)CALL(Card_Type, *(uint16_t *)(ADDR(Place_Card) + source_base) & 0xfff) == TYPE_TRAP)
                    && (uint16_t)CALL(Card_Kind, *(uint16_t *)(ADDR(Place_Card) + source_base) & 0xfff) == KIND_SCROLL_OF_BEWITCHMENT) {
                    attribute = (attribute & 0xffff0000) | *(uint16_t *)(ADDR(Place_Value) + source_base);
                }
                i++;
                link += 2;
            } while (i < (int32_t)*(uint16_t *)(ADDR(Place_LinkCount) + base));
        }
    }
    return attribute;
}
