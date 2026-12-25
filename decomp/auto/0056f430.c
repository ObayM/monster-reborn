#include "../types/duel.h"

/* the player whose field spell changes this monster, -1 if none */
GAME_FN(0x56f430, CDECLCALL, uint32_t, Monster_FindFieldSpell, (uint32_t player, int32_t place)) {
    Place *monster = PLACE_OF(player, place);

    if (monster->card.id == 0)
        return 0xffffffff;

    uint32_t race = CALL(Monster_Race, player, place) & 0xffff;
    uint32_t attribute = CALL(Monster_Attribute, player, place) & 0xffff;

    if (place >= PLACE_SPELL)
        return 0xffffffff;
    if (!monster->face_up)
        return 0xffffffff;
    if (CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0xffffffff;

    for (int32_t other = 0; other < 2; other++) {
        Place *field = &PLAYERS[other & 1].places[PLACE_FIELD];
        uint32_t field_card = field->card.id;
        if (field_card == 0)
            continue;
        if (field->negated)
            continue;
        if (!field->face_up)
            continue;

        uint32_t kind = CALL(Card_Kind, field_card) & 0xffff;
        if ((int32_t)kind > KIND_CHORUS_OF_SANCTUARY) {
            if ((int32_t)kind < KIND_GAIA_POWER || (int32_t)kind > KIND_THE_SEAL_OF_ORICHALCOS)
                continue;
            if (attribute == 0 || (int32_t)attribute >= 7)
                continue;
            uint32_t field_kind = CALL(Card_Kind, field_card) & 0xffff;
            if (Monster_FieldAttributeBoosts[attribute + field_kind * 8 - KIND_GAIA_POWER * 8] != 0)
                return other;
        } else if (kind == KIND_CHORUS_OF_SANCTUARY) {
            if (monster->defense)
                return other;
        } else {
            if ((int32_t)kind < KIND_FOREST || (int32_t)kind > KIND_YAMI)
                continue;
            if (race == 0 || (int32_t)race >= 0x15)
                continue;
            uint32_t field_kind = CALL(Card_Kind, field_card) & 0xffff;
            if (Monster_FieldRaceBoosts[race + (field_kind - KIND_FOREST) * 24] != 0)
                return other;
        }
    }
    return 0xffffffff;
}
