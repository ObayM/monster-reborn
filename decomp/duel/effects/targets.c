/* Which cards an effect can be used on */
#include "../../types/chain.h"

/* the Petit Moth to give up, if its cocoon is old enough */
GAME_FN(0x579a00, CDECLCALL, uint32_t, Target_GreatMoth, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    Place *moth = PLACE_OF(player, place);

    uint32_t target_id = moth->card.id;
    if (target_id == 0) return 0;
    if (CALL(Place_CanTribute, effect->player, player, place) == 0) return 0;

    int32_t level;
    switch (CALL(Card_Kind, effect->id) & 0xffff) {
    case KIND_SCARY_MOTH:
        level = 1;
        break;
    case KIND_GREAT_MOTH:
        level = 3;
        break;
    case KIND_PERFECTLY_ULTIMATE_GREAT_MOTH:
        level = 5;
        break;
    default:
        return 0;
    }

    if ((CALL(Card_Kind, target_id) & 0xffff) != KIND_PETIT_MOTH) return 0;
    if (moth->link_count == 0) return 0;

    for (int32_t i = 0; i < (int32_t)moth->link_count; i++) {
        if (moth->links[i].type != LINK_EQUIP) continue;
        uint16_t from = moth->link_from[i];
        Place *cocoon = PLACE_OF(from & 1, (from >> 8) & 0xff);
        if ((CALL(Card_Kind, cocoon->card.id) & 0xffff) != KIND_COCOON_OF_EVOLUTION) continue;
        if (cocoon->turns <= level) continue;
        if (CALL(Field_CountFreeZones, effect->player) != 0) return 1;
        if (effect->player == player && CALL(Zone_IsUsable, player, place) != 0) return 1;
    }
    return 0;
}

/* a target can be picked if it holds a trap, or if it lies face down and isn't a monster */
GAME_FN(0x579bc0, CDECLCALL, uint32_t, Target_TrapOrFaceDown, (uint32_t effect, uint32_t target)) {
    uint32_t player = target & 1;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t spot = 3396 * player + 144 * place;
    uint32_t card = *(uint16_t *)(ADDR(Place_Card) + spot) & 0xfff;

    if (card == 0) return 0;
    if ((int32_t)place < 5) return 0;
    if ((int32_t)place >= 10) return 0;

    if (*(uint8_t *)(ADDR(Place_Flags) + spot) & 2) {
        uint32_t type = CALL(Card_Type, card);
        return ((type & 0xffff) == TYPE_TRAP) ? 1 : 0;
    }
    return (CALL(Card_IsMonster, card) == 0) ? 1 : 0;
}

GAME_FN(0x579c40, CDECLCALL, uint32_t, Target_OpponentsMonster, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;

    if (effect->player == player) return 0;
    if (place >= 5) return 0;

    uint32_t targeted = CALL(Place_CanBeTargeted, player, place);
    if (targeted == 0) return 0;

    uint32_t type = CALL(Card_Type, (targeted & 0xffff0000u) | effect->id);
    if ((uint16_t)type == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0) return 0;

    return PLACE_OF(player, place)->card.id != 0;
}

/* whether the equip card the effect comes from may be put on the monster at target */
GAME_FN(0x579ce0, CDECLCALL, uint32_t, Equip_FitsMonster, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t base = (target & 1) * 0xd44 + place * 0x90;

    uint16_t effect_id = effect->id;
    uint16_t effect_from = effect->from;

    uint32_t monster_card = *(uint16_t *)(ADDR(Place_Card) + base) & 0xfff;

    /* the race is asked as if the card the effect points at weren't on the table */
    uint32_t race_ignore_stamp;
    if ((effect_from & 0x3e) <= 0x14) {
        uint32_t from_off = ((effect_from >> 1) & 0x1f) * 0x90 + (effect_from & 1) * 0xd44;
        race_ignore_stamp = *(uint16_t *)(ADDR(Place_Card) + 4 + from_off);
    } else {
        race_ignore_stamp = 0;
    }

    uint16_t race = (uint16_t)CALL(Monster_RaceWithout, player, place, race_ignore_stamp);
    uint16_t attribute = (uint16_t)CALL(Monster_Attribute, player, place);

    if (place >= 5) return 0;
    if ((*(uint32_t *)(ADDR(Place_Card) + base) & 0xfff) == 0) return 0;
    if ((*(uint8_t *)(ADDR(Place_Flags) + base) & 2) == 0) return 0;

    uint32_t id = CALL(Card_Kind, (uint32_t)effect_id | ((uint32_t)ORIG_STACK(uint16_t, 0x16) << 16)) & 0xffff;

    switch (id) {
    case KIND_COCOON_OF_EVOLUTION:
        if ((uint16_t)CALL(Card_Kind, monster_card) != KIND_PETIT_MOTH) return 0;
        if ((effect->player & 1) != player) return 0;
        return CALL(Place_CountLinkedKind, player, place, KIND_COCOON_OF_EVOLUTION) == 0;
    case KIND_LEGENDARY_SWORD:
    case 0x49e:
    case 0x58e:
    case 0x60e:
        return race == 0x0f;
    case KIND_SWORD_OF_DARK_DESTRUCTION:
        return attribute == 2;
    case KIND_DARK_ENERGY:
        return race == 3;
    case KIND_AXE_OF_DESPAIR:
    case KIND_BLACK_PENDANT:
    case KIND_HORN_OF_LIGHT:
    case KIND_HORN_OF_THE_UNICORN:
    case KIND_MALEVOLENT_NUZZLER:
    case KIND_MEGAMORPH:
    case KIND_METALMORPH:
    case KIND_SWORD_OF_DEEP_SEATED:
    case KIND_STIM_PACK:
    case 0x4da:
    case 0x4e9:
    case 0x4ea:
    case 0x521:
    case 0x58b:
    case 0x58c:
    case 0x5a8:
    case 0x5a9:
    case 0x5aa:
    case 0x60c:
        return 1;
    case KIND_LASER_CANNON_ARMOR:
    case KIND_INSECT_ARMOR_WITH_LASER_CANNON:
        return race == 0x0a;
    case KIND_ELFS_LIGHT:
    case KIND_BRIGHT_CASTLE:
        return attribute == 1;
    case KIND_BEAST_FANGS:
        return race == 0x0b;
    case KIND_STEEL_SHELL:
        return attribute == 3;
    case KIND_VILE_GERMS:
        return race == 0x0d;
    case KIND_SILVER_BOW_AND_ARROW:
        return race == 0x11;
    case KIND_DRAGON_TREASURE:
        return race == 1;
    case KIND_ELECTRO_WHIP:
        return race == 0x13;
    case KIND_CYBER_SHIELD: {
        uint32_t monster = CALL(Card_Kind, monster_card) & 0xffff;
        if (monster >= KIND_HARPIE_LADY && monster <= KIND_HARPIE_LADY_SISTERS) return 1;
        return monster == 0x4e1;
    }
    case KIND_MYSTICAL_MOON:
        return race == 0x0c;
    case KIND_VIOLET_CRYSTAL:
        return race == 2;
    case KIND_BOOK_OF_SECRET_ARTS:
        return race == 0x12;
    case KIND_INVIGORATION:
        return attribute == 5;
    case KIND_MACHINE_CONVERSION_FACTORY:
    case KIND_7_COMPLETED:
        return race == 7;
    case KIND_RAISE_BODY_HEAT:
        return race == 9;
    case KIND_FOLLOW_WIND:
        return race == 0x10;
    case KIND_POWER_OF_KAISHIN:
        return race == 0x0e;
    case KIND_KUNAI_WITH_CHAIN:
    case KIND_RING_OF_MAGNETISM:
        return (effect->player & 1) == player;
    case KIND_LEVEL_UP:
        return (uint16_t)CALL(Card_Kind, monster_card) == KIND_SILENT_MAGICIAN_LV4;
    case KIND_SALAMANDRA:
    case KIND_BURNING_SPEAR:
        return attribute == 4;
    case KIND_GUST_FAN:
        return attribute == 6;
    case KIND_GERM_INFECTION:
    case KIND_PARALYZING_POTION:
        return race != 7;
    case 0x42c:
    case 0x5ea:
        return (effect->player & 1) != player;
    case 0x604:
        return (uint16_t)CALL(Card_Kind, monster_card) == 0x53b;
    default:
        return 0;
    }
}

/* whether the equip card can be used on that monster */
GAME_FN(0x57a470, CDECLCALL, uint32_t, Target_Equip, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;

    if (CALL(Equip_FitsMonster, effect, target) == 0) {
        return 0;
    }
    return CALL(Place_CanBeTargeted, player, place) != 0;
}

/* whether the target is a face up Relinquished or Thousand-Eyes Restrict that holds a monster */
GAME_FN(0x57a4b0, CDECLCALL, uint32_t, Target_FreeRelinquished, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot;
    uint32_t kind;

    if (place > 4) {
        return 0;
    }
    spot = PLACE_OF(player, place);
    if (spot->card.id == 0 || !spot->face_up) {
        return 0;
    }
    if (effect->player != player) {
        return 0;
    }
    kind = CALL(Card_Kind, spot->card.id) & 0xffff;
    if (kind != KIND_RELINQUISHED && kind != KIND_THOUSAND_EYES_RESTRICT) {
        return 0;
    }
    return (CALL(Place_FindAbsorbed, player, place) & 0xffff) == 0xffff;
}

/* whether Stop Defense can target that monster of the other player */
GAME_FN(0x57a570, CDECLCALL, uint32_t, Target_StopDefense, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot;
    uint32_t targeted;

    if (place >= 5) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    spot = PLACE_OF(player, place);
    if (spot->card.id == 0) {
        return 0;
    }
    targeted = CALL(Place_CanBeTargeted, player, place);
    if (targeted == 0) {
        return 0;
    }
    if ((CALL(Card_Type, (targeted & 0xffff0000) | effect->id) & 0xffff) == TYPE_SPELL
            && CALL(Monster_IgnoresSpells, player, place) != 0) {
        return 0;
    }
    return spot->defense;
}

/* whether Blast Juggler can target that monster: weak enough, and not itself */
GAME_FN(0x57a630, CDECLCALL, uint32_t, Target_BlastJuggler, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);

    if (spot->card.id == 0 || !spot->face_up) {
        return 0;
    }
    if ((int32_t)CALL(Monster_Attack, player, place) > 1000) {
        return 0;
    }
    if (CALL(Place_CanBeTargeted, player, place) == 0) {
        return 0;
    }
    if (player == effect->player && place == effect->place) {
        return 0;
    }
    return 1;
}

/* whether the target is a spell or set card; D.D. Designator may not pick its own card */
GAME_FN(0x57a6e0, CDECLCALL, uint32_t, Target_SpellOrFaceDown, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t owner = player & 1;
    uint32_t offset = place * 0x90 + owner * 0xd44;
    uint8_t *places = (uint8_t *)ADDR(Place_Card);
    uint32_t id = FIELD(uint16_t, places, offset) & 0xfff;

    if (id == 0)
        return 0;
    if (place < 5 || place > 10)
        return 0;

    if ((places[offset + 6] & 2) != 0) {
        if ((CALL(Card_Type, id) & 0xffff) == TYPE_TRAP)
            return 0;
    }

    if ((CALL(Card_Kind, effect->id) & 0xffff) != KIND_DE_SPELL)
        return 1;

    uint32_t from = effect->from;
    if (player != (from & 1))
        return 1;
    if (place != ((from >> 1) & 0x1f))
        return 1;

    return 0;
}

/* whether the target is a face up dragon */
GAME_FN(0x57a790, CDECLCALL, uint32_t, Target_FaceUpDragon, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t race = CALL(Monster_Race, player, place);
    Place *spot;

    (void)effect;
    if (place >= 5) {
        return 0;
    }
    spot = PLACE_OF(player, place);
    if (spot->card.id == 0 || !spot->face_up) {
        return 0;
    }
    if (CALL(Place_CanBeTargeted, player, place) == 0) {
        return 0;
    }
    return (uint16_t)race == 1;
}

/* what Dark Hole hits, protection from being chosen doesn't help */
GAME_FN(0x57a820, CDECLCALL, uint32_t, Target_AllMonsters, (const Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (place >= 5)
        return 0;
    if ((uint16_t)CALL(Card_Type, (spot & 0xffff0000) | effect->id) == TYPE_SPELL
        && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;

    return PLACE_OF(player, place)->card.id != 0;
}

/* Raigeki: every monster of the other player */
GAME_FN(0x57a8a0, CDECLCALL, uint32_t, Target_Raigeki, (const Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (player == effect->player)
        return 0;
    if (place >= 5)
        return 0;
    if ((uint16_t)CALL(Card_Type, ((uint32_t)(uintptr_t)effect & 0xffff0000) | effect->id) == TYPE_SPELL
        && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;

    return PLACE_OF(player, place)->card.id != 0;
}

GAME_FN(0x57a930, CDECLCALL, uint32_t, Target_Monster, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (place >= 5)
        return 0;
    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 0;

    return PLACE_OF(player, place)->card.id != 0;
}

GAME_FN(0x57a9a0, CDECLCALL, uint32_t, Target_TributeToTheDoomed, (const Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if ((int32_t)place >= 5)
        return 0;

    uint32_t targeted = CALL(Place_CanBeTargeted, player, place);
    if (targeted == 0)
        return 0;
    if ((uint16_t)CALL(Card_Type, (targeted & 0xffff0000) | effect->id) == TYPE_SPELL
        && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;

    return PLACE_OF(player, place)->card.id != 0;
}

GAME_FN(0x57aa30, CDECLCALL, uint32_t, Target_Milla, (const Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    if (player == effect->player)
        return 0;

    Place *target = PLACE_OF(player, (spot >> 8) & 0xff);
    if (target->card.id == 0)
        return 0;
    return !target->face_up;
}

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

/* only cards in the spell and field zones qualify */
GAME_FN(0x57ac40, CDECLCALL, uint32_t, Target_TigerDragon, (uint32_t effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    if (place < PLACE_SPELL || place > PLACE_FIELD) {
        return 0;
    }
    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) {
        return 0;
    }
    return !spot->face_up;
}

/* the virus takes a monster whose calculated stat is 1000 or less */
GAME_FN(0x57aca0, CDECLCALL, int32_t, Target_CrushCard, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    if (!CALL(Place_CanTribute, effect->player, player, place)) {
        return 0;
    }
    if (effect->player != player && !PLACE_OF(player, place)->face_up) {
        return 0;
    }
    uint8_t *stats = (uint8_t *)guest_frame() + 0xc;
    CALL(Monster_CalcStats, player, place, stats);
    if (*(int32_t *)(stats + 4) <= 1000 && stats[3] == 0x02) {
        return 1;
    }
    return 0;
}

/* Acid Trap Hole: only a face down monster in attack position is a valid target */
GAME_FN(0x57ad50, CDECLCALL, uint32_t, Target_AcidTrapHole, (uint32_t unused, uint32_t target)) {
    uint32_t place = (target >> 8) & 0xff;
    uint32_t player = target & 1;
    uint16_t flags;

    if (place >= PLACE_SPELL) {
        return 0;
    }

    flags = *(uint16_t *)(ADDR(Place_Flags) + place * 0x90 + player * 0xd44);
    if (flags & 2) {        /* face up */
        return 0;
    }
    return flags & 1;       /* defense position */
}

GAME_FN(0x57ada0, CDECLCALL, uint32_t, Target_WidespreadRuin, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    if (place >= PLACE_SPELL) {
        return 0;
    }
    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) {
        return 0;
    }
    if (effect->player == player) {
        return 0;
    }
    if (!spot->face_up) {
        return 0;
    }
    return !spot->defense;
}

GAME_FN(0x57ae20, CDECLCALL, uint32_t, Target_FaceUpMonster, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    if (place >= PLACE_SPELL) {
        return 0;
    }
    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) {
        return 0;
    }
    if (!CALL(Place_CanBeTargeted, player, place)) {
        return 0;
    }
    if ((CALL(Card_Type, effect->id) & 0xffff) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place)) {
        return 0;
    }
    return spot->face_up;
}

GAME_FN(0x57aec0, CDECLCALL, uint32_t, Target_Riryoku, (uint32_t effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    if (place >= PLACE_SPELL) {
        return 0;
    }
    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0 || !CALL(Place_CanBeTargeted, player, place)) {
        return 0;
    }
    return spot->face_up;
}

/* the token cards are left out */
GAME_FN(0x57af30, CDECLCALL, uint32_t, Target_DarknessApproaches, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);
    uint32_t id = spot->card.id;
    if (place >= PLACE_SPELL) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if ((CALL(Card_Kind, id) & 0xffff) >= KIND_INSECT_MONSTER_TOKEN && (CALL(Card_Kind, id) & 0xffff) <= KIND_SLIME_TOKEN) {
        return 0;
    }
    if (!CALL(Place_CanBeTargeted, player, place)) {
        return 0;
    }
    if ((CALL(Card_Type, effect->id) & 0xffff) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place)) {
        return 0;
    }
    return spot->face_up;
}

/* Chain Destruction can hit a face up monster that was just summoned and has at most 2000 attack */
GAME_FN(0x57b010, CDECLCALL, uint32_t, Target_ChainDestruction, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (PLACE_OF(player, place)->card.id == 0) return 0;
    if (place >= 5) return 0;
    if (!PLACE_OF(player, place)->face_up) return 0;

    if (!CALL(Place_CanBeTargeted, player, place)) return 0;
    if ((int32_t)CALL(Monster_Attack, player, place) > 2000) return 0;

    int count = CHAIN_STATE.trigger_count;
    if (count <= 0) return 0;

    for (int i = 0; i < count; i++) {
        uint8_t kind = CHAIN_STATE.trigger_kinds[i];
        if (kind >= TRIGGER_NORMAL_SUMMON && kind <= TRIGGER_SPECIAL_SUMMON) {
            uint32_t summoned = CHAIN_STATE.trigger_places[i];
            if (player == (summoned >> 8 & 1) && place == (summoned >> 9 & 0xf)) return 1;
        }
    }
    return 0;
}

/* a face up monster on the other side that isn't the one named by the effect */
GAME_FN(0x57b0e0, CDECLCALL, uint32_t, Target_OtherAttacker, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t byte_offset;
    uint32_t result;

    if (place >= 5)
        return 0;

    if ((uint32_t)(FIELD(uint8_t, effect, 2) & 1) == player)
        return 0;

    byte_offset = (player & 1) * 3396 + place * 144;

    if ((FIELD(uint32_t, (void *)ADDR(Place_Card), byte_offset) & 0xfff) == 0)
        return 0;

    result = CALL(Place_CanBeTargeted, player, place);
    if (result == 0)
        return 0;

    if ((uint16_t)spot == FIELD(uint16_t, effect, 0x10))
        return 0;

    return ((uint32_t)FIELD(uint8_t, (void *)ADDR(Place_Flags), byte_offset) >> 1) & 1;
}
