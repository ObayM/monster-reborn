#include "../types/duel.h"

/* the player whose field spell changes this monster, -1 if none */
GAME_FN(0x56f430, CDECLCALL, uint32_t, Monster_FindFieldSpell, (uint32_t player, int32_t place)) {
    uint32_t monster_offset = (uint32_t)place * 0x90 + (player & 1) * 0xd44;
    uint32_t race, attribute, other;

    if ((GAME_VAR(uint32_t, ADDR(Place_Card) + monster_offset) & 0xfff) == 0)
        return 0xffffffff;

    race = CALL(Monster_Race, player, place) & 0xffff;
    attribute = CALL(Monster_Attribute, player, place) & 0xffff;

    if (place >= 5)
        return 0xffffffff;
    if ((GAME_VAR(uint8_t, ADDR(Place_Flags) + monster_offset) & 2) == 0)
        return 0xffffffff;
    if (CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0xffffffff;

    for (other = 0; (int32_t)other < 2; other++) {
        uint32_t player_offset = (other & 1) * 0xd44;
        uint32_t field_card = GAME_VAR(uint16_t, ADDR(FieldPlace_Card) + player_offset) & 0xfff;
        uint32_t kind;
        if ((uint16_t)field_card == 0) continue;
        if (GAME_VAR(uint8_t, ADDR(FieldPlace_State) + player_offset) & 0x20) continue;
        if ((GAME_VAR(uint8_t, ADDR(FieldPlace_Flags) + player_offset) & 2) == 0) continue;

        kind = CALL(Card_Kind, field_card) & 0xffff;
        if ((int32_t)kind > KIND_CHORUS_OF_SANCTUARY) {
            if ((int32_t)kind < KIND_GAIA_POWER || (int32_t)kind > KIND_THE_SEAL_OF_ORICHALCOS) continue;
            if (attribute == 0 || (int32_t)attribute >= 7) continue;
            uint32_t kind2 = CALL(Card_Kind, field_card) & 0xffff;
            uint32_t entry = attribute + kind2 * 8 - KIND_GAIA_POWER * 8;
            if (GAME_VAR(uint16_t, ADDR(Monster_FieldAttributeBoosts) + entry * 2) != 0)
                return other;
        } else if (kind == KIND_CHORUS_OF_SANCTUARY) {
            if (GAME_VAR(uint8_t, ADDR(Place_Flags) + monster_offset) & 1)
                return other;
        } else {
            if ((int32_t)kind < KIND_FOREST || (int32_t)kind > KIND_YAMI) continue;
            if (race == 0 || (int32_t)race >= 0x15) continue;
            uint32_t kind2 = CALL(Card_Kind, field_card) & 0xffff;
            uint32_t entry = race + (kind2 - KIND_FOREST) * 24;
            if (GAME_VAR(uint16_t, ADDR(Monster_FieldRaceBoosts) + entry * 2) != 0)
                return other;
        }
    }
    return 0xffffffff;
}
