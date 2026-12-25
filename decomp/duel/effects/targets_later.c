/* Which cards an effect can be used on, later cards */
#include "../../types/chain.h"

/* a face up monster on the other side, for Fissure */
GAME_FN(0x57b180, CDECLCALL, uint32_t, Target_Fissure, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (place >= 5) return 0;
    if (effect->player == player) return 0;

    Place *card_place = PLACE_OF(player, place);
    if (card_place->card.id == 0) return 0;

    return card_place->face_up;
}

/* a targetable face up monster on the other side */
GAME_FN(0x57b1f0, CDECLCALL, uint32_t, Target_OpponentsFaceUp, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (place >= 5) return 0;
    if (effect->player == player) return 0;

    Place *card_place = PLACE_OF(player, place);
    if (card_place->card.id == 0) return 0;
    if (!CALL(Place_CanBeTargeted, player, place)) return 0;

    return card_place->face_up;
}

/* the target must be a face-up trap card on the table */
GAME_FN(0x57b270, CDECLCALL, uint32_t, Target_RemoveTrap, (uint32_t unused, uint32_t target)) {
    uint32_t player = target & 1;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t offset = place * 0x90 + player * 0xd44;
    uint8_t *entry = (uint8_t *)ADDR(Place_Card) + offset;
    uint32_t id = *(uint16_t *)entry & 0xfff;

    if (id != 0 &&
        (int32_t)place >= PLACE_SPELL &&
        (int32_t)place <= PLACE_FIELD &&
        (*(uint8_t *)(entry + 6) & 2) != 0) {
        uint32_t type = CALL(Card_Type, id);
        return (uint16_t)type == TYPE_TRAP ? 1 : 0;
    }
    return 0;
}

/* Enemy Controller: a face-up monster in attack position of the other player */
GAME_FN(0x57b2e0, CDECLCALL, uint32_t, Target_EnemyController, (Effect *effect, uint32_t spot)) {
    uint32_t place = spot >> 8 & 0xff;
    uint32_t player = spot & 0xff;

    if (place >= 5) return 0;
    if (player == effect->player) return 0;

    Place *slot = PLACE_OF(player, place);
    if (slot->card.id == 0) return 0;
    if (!slot->face_up) return 0;

    uint32_t allowed = CALL(Place_CanBeTargeted, player, place);
    if (allowed == 0) return 0;

    /* the upper half of the result goes into the kind as well */
    uint32_t kind = (allowed & 0xffff0000u) | effect->id;
    if ((uint16_t)CALL(Card_Type, kind) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;

    return slot->defense ^ 1u;
}

/* Tailor of the Fickle: another monster the equip card fits on */
GAME_FN(0x57b3b0, CDECLCALL, uint32_t, Target_TailorOfTheFickle, (Effect *effect, uint32_t spot)) {
    uint32_t place = spot >> 8 & 0xff;
    uint32_t player = spot & 0xff;

    if (place < 5 || place > 10) return 0;

    Place *slot = PLACE_OF(player, place);
    uint32_t id = slot->card.id;
    if (id == 0) return 0;
    if (CALL(Card_IsLasting, player, place, id) == 0) return 0;

    uint32_t attached = CALL(Place_AttachedTo, player, place);

    if (slot->in_use && (uint16_t)attached == 0xffff) {
        uint32_t count = 0;
        for (uint32_t target_player = 0; target_player < 2; target_player++) {
            for (uint32_t target_place = 0; target_place < 5; target_place++) {
                if (CALL(Place_EquipFits, player, place, target_player, target_place) != 0)
                    count++;
            }
        }
        return count > 1;
    }

    for (uint32_t target_player = 0; target_player < 2; target_player++) {
        for (uint32_t target_place = 0; target_place < 5; target_place++) {
            if ((uint16_t)attached != (uint16_t)(target_place << 8 | target_player)
                    && CALL(Place_EquipFits, player, place, target_player, target_place) != 0)
                return 1;
        }
    }
    return 0;
}

/* Dust Tornado: a spell or trap card of the other player, in a spell or field zone */
GAME_FN(0x57b4d0, CDECLCALL, uint32_t, Target_DustTornado, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t flag = FIELD(uint8_t, effect, 2) & 1;

    if (flag != player && (int32_t)place >= 5 && (int32_t)place <= 10) {
        uint32_t side = player & 1;
        uint32_t index = place * 0x24 + side * 0x351;
        uint32_t value = ((uint32_t *)&Place_Card)[index];
        return (value & 0xfff) != 0;
    }
    return 0;
}

/* a spell or trap card that isn't the one using this effect */
GAME_FN(0x57b530, CDECLCALL, uint32_t, Target_OtherSpellOrTrap, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;

    if (place < 5 || place > 10) return 0;
    if (PLACE_OF(player, place)->card.id == 0) return 0;
    if (player != effect->player) return 1;
    if (place != effect->place) return 1;

    return 0;
}

/* a face-down monster */
GAME_FN(0x57b5a0, CDECLCALL, uint32_t, Target_NoblemanOfCrossout, (Effect *effect, uint32_t spot)) {
    uint32_t place = spot >> 8 & 0xff;

    if (place >= 5) return 0;

    Place *slot = PLACE_OF(spot & 1, place);
    if (slot->card.id == 0) return 0;

    return (uint32_t)(!slot->face_up);
}

/* Nobleman of Extermination: a face-down spell or trap that isn't the card that used the effect */
GAME_FN(0x57b600, CDECLCALL, uint32_t, Target_NoblemanOfExtermination, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if ((int32_t)place < PLACE_SPELL || (int32_t)place > PLACE_FIELD)
        return 0;

    Place *target = PLACE_OF(player, place);
    if (target->card.id == 0)
        return 0;
    if (player == effect->player && place == effect->place)
        return 0;

    return !target->face_up;
}

/* Thousand Knives: a monster of the other player that can be targeted, unless it ignores spells */
GAME_FN(0x57b680, CDECLCALL, uint32_t, Target_ThousandKnives, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    int32_t place = (int32_t)((spot >> 8) & 0xff);

    if (place >= 5)
        return 0;
    if (player == effect->player)
        return 0;

    uint32_t can = CALL(Place_CanBeTargeted, player, place);
    if (can == 0)
        return 0;

    uint32_t type = CALL(Card_Type, (can & 0xffff0000u) | effect->id);
    if ((uint16_t)type == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;

    return PLACE_OF(player, place)->card.id != 0;
}

/* Multiply: a face-up Kuriboh or Arcana Force XIV to give as tribute */
GAME_FN(0x57b730, CDECLCALL, uint32_t, Target_Multiply, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (CALL(Place_CanTribute, effect->player, player, place) == 0)
        return 0;

    Place *target = PLACE_OF(player, place);
    if (!target->face_up)
        return 0;

    uint32_t kind = CALL(Card_Kind, target->card.id) & 0xffff;
    return kind == KIND_KURIBOH || kind == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE;
}

/* Ancient Lamp: a monster of the other player that can be targeted and isn't the one already held */
GAME_FN(0x57b7d0, CDECLCALL, uint32_t, Target_AncientLamp, (Effect *effect, uint32_t spot)) {
    uint32_t side = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (place >= 5)
        return 0;
    if ((FIELD(uint8_t, effect, 0x2) & 1) == side)
        return 0;

    uint32_t table_index = place * 0x24 + (side & 1) * 0x351;
    uint32_t card = (&Place_Card)[table_index];
    if ((card & 0xfff) == 0)
        return 0;
    if (CALL(Place_CanBeTargeted, side, place) == 0)
        return 0;

    return (uint16_t)spot != FIELD(uint16_t, effect, 0x10);
}

/* A monster can be named by Makiu if it's a face up Summoned Skull or a Fiend. */
GAME_FN(0x57b860, CDECLCALL, uint32_t, Target_Makiu, (uint32_t effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t owner = spot & 1;
    uint32_t offset = place * 0x90 + owner * 0xd44;
    uint16_t word = *(uint16_t *)(uintptr_t)(ADDR(Place_Card) + offset);
    uint32_t card_id = word & 0xfff;
    uint8_t flag = *(uint8_t *)(effect + 2);

    if (player != (uint32_t)(flag & 1)) return 0;
    if (place >= 5) return 0;
    if ((*(uint8_t *)(uintptr_t)(ADDR(Place_Flags) + offset) & 2) == 0) return 0;
    if (card_id == 0) return 0;

    if (CALL(Place_CanBeTargeted, player, place) == 0) return 0;

    if ((uint16_t)CALL(Card_Kind, card_id) == KIND_SUMMONED_SKULL) return 1;

    if ((uint16_t)CALL(Monster_Race, player, place) == 0x13) return 1;

    return 0;
}

/* Dark Jeroid: a face-up monster of the other player */
GAME_FN(0x57b910, CDECLCALL, uint32_t, Target_DarkJeroid, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;

    if (place >= 5)
        return 0;

    Place *target = PLACE_OF(player, place);
    if (target->card.id == 0)
        return 0;
    if (player == effect->player)
        return 0;
    if (!target->face_up)
        return 0;

    return (uint16_t)CALL(Monster_Race, player, place) == 7;
}

/* Insect Imitation: offers a monster from the deck one level above the one to be tributed */
/* effect->player, read as a byte */
#define EFFECT_PLAYER(effect) ((uint32_t)(FIELD(uint8_t, effect, 2) & 1))

GAME_FN(0x57b9a0, CDECLCALL, uint32_t, Target_InsectImitation, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = (spot >> 8) & 0xff;
    uint32_t offset = place * 0x90 + (player & 1) * 0xd44;      /* PLACE_OF(player, place) */
    uint32_t kind = FIELD(uint16_t, (void *)ADDR(Place_Card), offset) & 0xfff;

    if (kind == 0)
        return 0;

    if (CALL(Place_CanTribute, EFFECT_PLAYER(effect), player, place) == 0)
        return 0;

    if (CALL(Field_CountFreeZones, EFFECT_PLAYER(effect)) == 0) {
        if (EFFECT_PLAYER(effect) != player)
            return 0;
        if (CALL(Zone_IsUsable, player, place) == 0)
            return 0;
    }

    if (EFFECT_PLAYER(effect) != player) {
        if ((FIELD(uint8_t, (void *)ADDR(Place_Flags), offset) & 2) == 0)   /* not face up */
            return 0;
    }

    if ((uint16_t)CALL(Card_Level, kind) == 0)
        return 0;

    uint32_t level = CALL(Card_Level, kind) & 0xffff;
    uint32_t result = CALL(Selection_Build, EFFECT_PLAYER(effect), 0x526 /* KIND_INSECT_IMITATION */, level + 1);
    if ((int32_t)result > 0)
        return 1;

    return 0;
}

/* Limiter Removal targets a face up insect */
GAME_FN(0x57ba90, CDECLCALL, uint32_t, Target_LimiterRemoval, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;

    if (PLACE_OF(player, place)->card.id == 0 || effect->player != player || place >= 5 || !PLACE_OF(player, place)->face_up)
        return 0;
    return (uint16_t)CALL(Monster_Race, player, place) == 7;
}

/* Monster Recovery targets the owner's own monster, unless a spell can't reach it */
GAME_FN(0x57bb20, CDECLCALL, uint32_t, Target_MonsterRecovery, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;
    uint32_t kind = PLACE_OF(player, place)->card.id;

    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 0;
    if ((uint16_t)CALL(Card_Type, effect->id) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;
    if (player != effect->player)
        return 0;
    if (place >= 5)
        return 0;
    if (kind == 0)
        return 0;
    return PLACE_OF(player, place)->card.owner == effect->player;
}

/* Magical Hats hides a spell or trap of the field in a monster row, tokens can't be hidden */
GAME_FN(0x57bbf0, CDECLCALL, uint32_t, Target_MagicalHats, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;
    uint32_t kind = PLACE_OF(player, place)->card.id;

    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 0;
    if (player != effect->player)
        return 0;
    if (place >= 5)
        return 0;
    if (kind == 0)
        return 0;

    uint32_t card = (uint16_t)CALL(Card_Kind, kind);
    if (card >= 0x780 /* KIND_INSECT_MONSTER_TOKEN */) {
        card = (uint16_t)CALL(Card_Kind, kind);
        if (card <= 0x783 /* KIND_SLIME_TOKEN */)
            return 0;
    }
    return 1;
}

/* Shift: the attack may be turned on another monster the attacker can fight */
GAME_FN(0x57bca0, CDECLCALL, uint32_t, Target_Shift, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;

    if (place > 4)
        return 0;
    if (effect->player != player)
        return 0;
    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 0;
    if ((uint16_t)spot == (uint16_t)(effect->value >> 16))
        return 0;
    return CALL(Monster_CanFight, effect->value & 0xff, effect->value >> 8 & 0xff, effect->value >> 16 & 0xff, effect->value >> 24 & 0xff);
}

/* Magicians Valkyria: an attack on her can be turned on another of the owner's monsters */
GAME_FN(0x57bd30, CDECLCALL, uint32_t, Target_MagiciansValkyria, (Effect *effect, uint32_t spot)) {
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;

    if ((int32_t)place >= 5)
        return 0;
    if (effect->player != player)
        return 0;
    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 0;
    return (uint16_t)spot != (uint16_t)(effect->value >> 16);
}

/* Matter Transporter's target: a monster of the player using the card, unless spells don't reach it */
GAME_FN(0x57bd90, CDECLCALL, uint32_t, Target_MatterTransporter, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t id = PLACE_OF(player, place)->card.id;

    if (CALL(Place_CanBeTargeted, player, place) == 0) {
        return 0;
    }
    if ((uint16_t)CALL(Card_Type, effect->id) == TYPE_SPELL && CALL(Monster_IgnoresSpells, player, place) != 0) {
        return 0;
    }
    if (player != effect->player) {
        return 0;
    }
    if ((int32_t)place >= 5) {
        return 0;
    }
    return id != 0;
}

/* Shadow of Eyes targets a face-down defense monster of the other player that was just set or summoned */
GAME_FN(0x57be40, CDECLCALL, uint32_t, Target_ShadowOfEyes, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);
    int32_t count;
    int32_t i;

    if (spot->card.id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if ((int32_t)place >= 5) {
        return 0;
    }
    if (spot->face_up) {
        return 0;
    }
    if (!spot->defense) {
        return 0;
    }
    if (CALL(Place_CanBeTargeted, player, place) == 0) {
        return 0;
    }

    count = CHAIN_STATE.trigger_count;
    if (count <= 0) {
        return 0;
    }

    for (i = 0; i < count; i++) {
        uint8_t kind = CHAIN_STATE.trigger_kinds[i];
        uint16_t about;

        if (kind != TRIGGER_SPECIAL_SUMMON && kind != TRIGGER_SET_OR_TURNED) {
            continue;
        }
        about = (uint16_t)CHAIN_STATE.trigger_places[i];
        if (player != (about >> 8 & 1)) {
            continue;
        }
        if (place != (about >> 9 & 0xf)) {
            continue;
        }
        if (about & 0x4000) {
            continue;
        }
        if (about & 0x2000) {
            return 1;
        }
    }
    return 0;
}

/* Targets a face-down monster of the other player, only in defense position */
GAME_FN(0x57bf30, CDECLCALL, uint32_t, Target_FireFistBear, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot;

    if (player != 1u - (FIELD(uint8_t, effect, 2) & 1u)) {
        return 0;
    }
    if ((int32_t)place >= 5) {
        return 0;
    }

    spot = PLACE_OF(player, place);
    if (spot->card.id == 0) {
        return 0;
    }
    if (spot->face_up) {
        return 0;
    }
    return spot->defense;
}

/* Targets a face-up level 4 monster of the other player */
GAME_FN(0x57bfb0, CDECLCALL, uint32_t, Target_FourStarredLadybug, (uint8_t *effect, uint32_t target)) {
    const uint8_t *table = (const uint8_t *)&GAME_VAR(uint8_t, ADDR(Place_Card));
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    uint32_t flag = player & 1;
    uint32_t offset = place * 0x90 + flag * 0xd44;
    uint32_t card_id = *(const uint16_t *)(table + offset) & 0xfff;

    if (place >= 5)
        return 0;
    if (card_id == 0)
        return 0;
    if (CALL(Monster_IgnoresSpells, player, place) != 0)
        return 0;
    if (player != 1 - (effect[2] & 1))
        return 0;
    if ((table[offset + 6] & 2) == 0)
        return 0;
    return (uint16_t)CALL(Card_Level, card_id) == 4;
}

/* Targets any face-up spell or field card except the one this effect itself sits on */
GAME_FN(0x57c060, CDECLCALL, uint32_t, Target_MaskOfDispel, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;

    if ((int32_t)place < 5 || (int32_t)place > 10) {
        return 0;
    }
    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) {
        return 0;
    }
    if (!spot->face_up) {
        return 0;
    }
    if ((uint16_t)CALL(Card_Type, spot->card.id) == TYPE_TRAP) {
        return 0;
    }
    if (player != effect->player || place != effect->place) {
        return 1;
    }
    return 0;
}

/* Jam Defender: the attack may be redirected to a face-up Revival Jam */
GAME_FN(0x57c100, CDECLCALL, uint32_t, Target_JamDefender, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;

    if (place >= 5) return 0;
    if (effect->player != player) return 0;

    Place *spot = PLACE_OF(player, place);
    uint32_t revival_jam = CALL(Card_FromKind, KIND_REVIVAL_JAM);
    if (spot->card.id != (revival_jam & 0xffff)) return 0;
    if (CALL(Place_CanBeTargeted, player, place) == 0) return 0;
    if ((uint16_t)target == FIELD(uint16_t, effect, 0x12)) return 0;
    return spot->face_up;
}

/* Skull Lair: the target is a face-up card whose level matches the stored one */
GAME_FN(0x57c1c0, CDECLCALL, uint32_t, Target_SkullLair, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 1;
    uint32_t place = (target >> 8) & 0xff;

    if (place >= 5) return 0;

    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) return 0;
    if (!spot->face_up) return 0;
    if (effect->targets[1] != 0) {
        if ((uint16_t)CALL(Card_Level, spot->card.id) == effect->targets[1]) return 1;
    }
    return 0;
}

/* Spiritualism targets a card in one of the spell and trap zones */
GAME_FN(0x57c250, CDECLCALL, uint32_t, Target_Spiritualism, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;

    if (place < 5) return 0;

    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) return 0;
    return effect->player != player;
}

/* Targets a monster that was special summoned */
GAME_FN(0x57c2b0, CDECLCALL, uint32_t, Target_VanitysFiend, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 1;
    uint32_t place = (target >> 8) & 0xff;

    if (place >= 5) return 0;

    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) return 0;
    return spot->special_summoned;
}

/* Bait Doll targets a face-down spell or trap other than the effect's own card */
GAME_FN(0x57c310, CDECLCALL, uint32_t, Target_BaitDoll, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;

    if (place < 5 || place >= 10) return 0;

    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) return 0;
    if (spot->face_up) return 0;
    if (CALL(Card_IsMonster, spot->card.id) != 0) return 0;
    if (player != effect->player) return 1;
    return place != effect->place;
}

/* Targets a face-up fusion monster */
GAME_FN(0x57c3b0, CDECLCALL, uint32_t, Target_DeFusion, (uint32_t effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    Place *spot = PLACE_OF(player, place);
    uint32_t kind;

    (void)effect;

    if ((int32_t)place >= 5) {
        return 0;
    }
    kind = spot->card.id;
    if (kind == 0) {
        return 0;
    }
    if (!spot->face_up) {
        return 0;
    }
    if (CALL(Place_CanBeTargeted, player, place) == 0) {
        return 0;
    }
    if ((uint16_t)CALL(Card_Type, kind) >= TYPE_TRAP) {
        return 0;
    }
    return (uint16_t)CALL(Card_Frame, kind) == 2;   /* 2: fusion monster */
}
