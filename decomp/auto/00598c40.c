#include "../types/duel.h"

GAME_FN(0x598c40, CDECLCALL, uint32_t, Card_IsNegated, (uint32_t player, int32_t place, uint32_t card_id)) {
    uint32_t res = 0;

    if ((uint16_t)CALL(Card_Type, card_id) == TYPE_TRAP) {
        if (DUEL.flags & (1 << DUEL_FLAG_NO_TRAPS)) res = 1;
    } else {
        if (place <= 4) {
            if (CALL(Card_HasFlipEffect, card_id, 0xffffffff) != 0 &&
                (DUEL.flags & (1 << DUEL_FLAG_NO_FLIP_EFFECTS))) {
                return 1;
            }
            return 0;
        }
        if (DUEL.flags & (1 << DUEL_FLAG_NO_SPELLS)) res = 1;
    }

    if ((uint16_t)CALL(Card_SpellIcon, card_id) == 3 ||
        CALL(Card_IsLasting, player, place, card_id) != 0) {
        uint32_t flags = DUEL.flags;
        if ((flags & (1 << DUEL_FLAG_NO_EQUIPS)) || (flags & (1 << DUEL_FLAG_NO_EQUIPS_TODAY))) res = 1;
    }

    if ((uint16_t)CALL(Card_Kind, card_id) == KIND_SORCERER_OF_DARK_MAGIC) {
        if (CALL(Field_CountActiveBoth, KIND_JINZO) == 0) res = 0;
    }

    {
        uint16_t icon = (uint16_t)CALL(Card_SpellIcon, card_id);
        int set = 0;
        if (icon == 2) {
            if (DUEL.flags & (1 << DUEL_FLAG_NO_FIELD_SPELLS_TODAY)) set = 1;
        } else if (icon == 4) {
            uint16_t type = (uint16_t)CALL(Card_Type, card_id);
            if (type == TYPE_TRAP) {
                if (DUEL.flags & (1 << DUEL_FLAG_NO_LASTING_TRAPS_TODAY)) set = 1;
            } else if (type == TYPE_SPELL) {
                if (DUEL.flags & (1 << DUEL_FLAG_NO_LASTING_SPELLS_TODAY)) set = 1;
            }
        }
        if (set) res = 1;
    }

    if ((uint16_t)CALL(Card_Kind, card_id) == KIND_SPIRITUALISM) res = 0;
    return res;
}
