#include "../types/duel.h"

/* who should have this monster now */
GAME_FN(0x56c210, CDECLCALL, uint32_t, Monster_GetController, (uint32_t player, uint32_t place)) {
    Card *card = (Card *)CALL(Card_At, player, 0, place);
    Place *monster = PLACE_OF(player, place);
    uint32_t controller = (card->word >> 12 & 1) ^ (monster->state & 1);   /* owner, turned over if stolen */
    uint32_t ignores_spells = CALL(Monster_IgnoresSpells, player, place);
    for (int32_t i = 0; i < monster->link_count; i++) {
        uint32_t from = monster->link_from[i];
        uint8_t value = monster->links[i].value;
        uint32_t type = monster->links[i].type;
        if (type == LINK_EQUIP) {
            uint32_t from_player = from & 0xff;
            uint32_t from_place = from >> 8 & 0xff;
            Place *equip = PLACE_OF(from_player, from_place);
            if (equip->card.id == 0 || !equip->face_up || equip->negated)
                continue;
            if (Duel_Flags & (1 << DUEL_FLAG_NO_EQUIPS_TODAY) || Duel_Flags & (1 << DUEL_FLAG_NO_EQUIPS))
                continue;
            if (ignores_spells != 0 && (uint16_t)CALL(Card_Type, FIELD(uint16_t, equip, 0) & 0xfff) != TYPE_TRAP)
                continue;
            uint32_t kind = CALL(Card_Kind, FIELD(uint16_t, equip, 0) & 0xfff) & 0xffff;
            if (kind == KIND_SNATCH_STEAL || kind == KIND_DARK_NECROFEAR)
                controller = from_player;
            else if (kind == KIND_THE_MASK_OF_REMNANTS)
                controller = equip->value;
        } else if (type == LINK_MARK || type == LINK_CONTROL_MARK) {
            /* from is the marking card here */
            if (ignores_spells != 0 && (uint16_t)CALL(Card_Type, from) == TYPE_SPELL)
                continue;
            if (CALL(Card_HasFlipEffect, from, 0xffffffff) != 0
                && CALL(Field_CountFaceUpBoth, KIND_HARPIE_LADY_2) != 0)
                continue;
            switch (CALL(Card_Kind, from) & 0xffff) {
            case KIND_SNATCH_STEAL:
            case KIND_MAGIC_ARM_SHIELD:
            case KIND_SKULL_ARCHFIEND_OF_LIGHTNING:
            case KIND_MUTANT_MINDMASTER:
            case KIND_CHANGE_OF_HEART:
            case KIND_THE_MASK_OF_REMNANTS:
            case KIND_MYSTIC_BOX:
            case KIND_DARK_JEROID:
            case KIND_DARK_NECROFEAR:
                controller = value & 1;
                break;
            }
        }
    }
    return controller;
}
