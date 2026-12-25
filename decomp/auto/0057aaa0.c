#include "../types/duel.h"

/* Warrior Elimination, Eternal Rest and the others against one type */
GAME_FN(0x57aaa0, CDECLCALL, uint32_t, Target_KindToDestroy, (const Effect *effect, uint32_t spot)) {
    uint16_t card = effect->id;
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t race = CALL(Monster_Race, player, place);
    /* original spills the call result over its dead first-argument stack slot */
    *(uint32_t *)((uint8_t *)guest_frame() + 0x14) = race;
    uint16_t monster_race = (uint16_t)race;

    if (place >= 5) return 0;
    Place *target = PLACE_OF(player, place);
    if (target->card.id == 0) return 0;
    if (CALL(Monster_IgnoresSpells, player, place)) return 0;
    if (!target->face_up) return 0;

    uint32_t id = CALL(Card_Kind, card) & 0xffff;
    switch (id) {
    case KIND_WARRIOR_ELIMINATION:          return monster_race == KIND_TIME_WIZARD;
    case KIND_ETERNAL_REST:                 return (int32_t)CALL(Monster_CountEquips, player, place) > 0;
    case KIND_STAIN_STORM:                  return monster_race == 7;
    case KIND_ERADICATING_AEROSOL:          return monster_race == 10;
    case KIND_BREATH_OF_LIGHT:              return monster_race == 6;
    case KIND_ETERNAL_DRAUGHT:              return monster_race == 8;
    case KIND_LAST_DAY_OF_WITCH:            return monster_race == KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE;
    case KIND_EXILE_OF_THE_WICKED:          return monster_race == 3;
    default:                                return 0;
    }
}
