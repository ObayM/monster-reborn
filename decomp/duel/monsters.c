/* What monsters may do, attack or change, and who controls them */
#include "../types/duel.h"

/* a card is turned face down: the links that hung on it being face up go away, its
 * effect counters are cleared, and its flip effect is marked as ready */
GAME_FN(0x56af90, CDECLCALL, void, Monster_ResetFaceDown, (uint32_t player, uint32_t place)) {
    uint32_t side = player & 1;
    uint32_t offset = place * sizeof(Place) + side * sizeof(Player);    /* of this place in the table's globals */
    /* all links seen as one array, 72 entries of two bytes for every place */
    Link *link_kinds = (Link *)ADDR(Place_LinkKind);
    uint16_t *link_froms = (uint16_t *)ADDR(Place_LinkFrom);

    if ((GAME_VAR(uint32_t, ADDR(Place_Card) + offset) & 0xfff) == 0)
        return;

    for (int32_t i = GAME_VAR(uint16_t, ADDR(Place_LinkCount) + offset) - 1; i >= 0; i--) {
        uint32_t kind = link_kinds[(uint32_t)i + place * 72 + side * 1698].type;
        if (kind == LINK_WHILE_OUT || kind == LINK_FIELD || kind == LINK_LASTING_MARK || kind == LINK_STATS_MARK)
            CALL(Place_RemoveLink, player, place, i);
    }

    /* every field link anywhere on the table that points at this card goes too */
    uint16_t spot = TABLE_SPOT(player & 0xff, place & 0xff);
    for (int other = 0; other < 2; other++) {
        uint32_t counts = ADDR(Place_LinkCount) + (other & 1) * sizeof(Player);
        for (int zone = 0; zone < 5; zone++) {
            for (int32_t i = GAME_VAR(uint16_t, counts) - 1; i >= 0; i--) {
                uint32_t number = (uint32_t)i + zone * 72 + (other & 1) * 1698;
                uint16_t *from = link_froms + number;
                if (((Link *)from)[0x20].type == LINK_FIELD && *from == spot)   /* its kind, 32 links further on */
                    CALL(Place_RemoveLink, other, zone, i);
            }
            counts += sizeof(Place);
        }
    }

    GAME_VAR(uint16_t, ADDR(Place_Flags) + offset) &= 0xfe03;

    uint32_t kind = CALL(Card_Kind, GAME_VAR(uint16_t, ADDR(Place_Card) + offset) & 0xfff) & 0xffff;
    if (kind == KIND_TIME_WIZARD || kind == KIND_PUMPKING_THE_KING_OF_GHOSTS ||
        (kind >= KIND_LEGENDARY_KNIGHT_TIMAEUS && kind <= KIND_LEGENDARY_KNIGHT_HERMOS) ||
        kind == KIND_THE_CLAW_OF_HERMOS || kind == KIND_THE_IMMORTAL_OF_THUNDER ||
        kind == KIND_MILLA_THE_TEMPORAL_MAGICIAN || kind == KIND_RELINQUISHED ||
        kind == KIND_BARREL_DRAGON || kind == KIND_THE_EYE_OF_TIMAEUS || kind == KIND_SPEAR_CRETIN ||
        kind == KIND_SLATE_WARRIOR || kind == KIND_THOUSAND_EYES_RESTRICT ||
        kind == KIND_GOBLIN_ELITE_ATTACK_FORCE || kind == KIND_BAZOO_THE_SOUL_EATER)
        GAME_VAR(uint8_t, ADDR(Place_FlagsHigh) + offset) |= 2;    /* ready */
}

/* named by Prohibition */
GAME_FN(0x56b440, CDECLCALL, uint32_t, Card_IsProhibited, (uint32_t id, uint32_t count)) {
    uint32_t player;
    if (count == 0) return 0;
    for (player = 0; (int32_t)player < 2; player++) {
        uint32_t link_base = 0x168;     /* the spell and field places, 0x48 entries of the link arrays per Place */
        uint32_t state_addr = ADDR(SpellPlace_State) + (player & 1) * 0x351 * 4;
        do {
            uint32_t kind = CALL(Card_Kind, (uint32_t)(GAME_VAR(uint16_t, state_addr - 0x8c) & 0xfff));
            if ((uint16_t)kind == KIND_PROHIBITION) {
                uint32_t state = GAME_VAR(uint32_t, state_addr);
                uint8_t flags = GAME_VAR(uint8_t, state_addr - 0x86);
                /* face up, not negated, not in use */
                if ((((uint32_t)(flags >> 1)) & ~(state >> 5) & ~(state >> 1) & 1) != 0) {
                    int32_t link;
                    for (link = 0; ; link++) {
                        uint32_t flat, from_addr, kind_addr, type;
                        if (link >= (int32_t)GAME_VAR(uint16_t, state_addr - 0x82)) return 1;
                        flat = link_base + (player & 1) * 0x6a2 + (uint32_t)link;
                        from_addr = ADDR(Place_LinkFrom) + flat * 2;
                        kind_addr = ADDR(Place_LinkKind) + flat * 2;
                        type = GAME_VAR(uint8_t, kind_addr) & 0xf;
                        if (type == LINK_PROHIBITED) {
                            if (CALL(Card_SameName, id, (uint32_t)GAME_VAR(uint16_t, from_addr)) == 0) break;
                            if ((int32_t)count < 0) return 1;
                        } else if (type == LINK_LASTING_MARK) {
                            uint32_t prohibition_id = CALL(Card_FromKind, KIND_PROHIBITION);
                            if (GAME_VAR(uint16_t, from_addr) == (uint16_t)prohibition_id) {
                                if ((uint32_t)GAME_VAR(uint8_t, kind_addr + 1) == count) break;
                            }
                        }
                    }
                }
            }
            link_base += 0x48;
            state_addr += 0x90;
        } while ((int32_t)link_base <= 0x2d0);
    }
    return 0;
}

/* whether the monster may still change its position */
GAME_FN(0x56b5a0, CDECLCALL, uint32_t, Monster_CanChangePosition, (uint32_t player, uint32_t place)) {
    Place *spot = PLACE_OF(player, place);

    if (spot->card.id == 0) {
        return 0;
    }
    if (spot->position_locked) {
        if (player != SEATS.viewer) {
            return 0;
        }
        CALL(Hint_Set, 3);
        return 0;
    }
    if (CALL(Player_HasMark, player, KIND_MESMERIC_CONTROL) != 0 ||
        CALL(Place_CountAttached, player, place, KIND_SPELLBINDING_CIRCLE) != 0 ||
        CALL(Place_CountAttached, player, place, KIND_SHADOW_SPELL) != 0) {
        goto fail;
    }

    uint32_t kind = CALL(Card_Kind, spot->card.id);
    int32_t count = (int32_t)CALL(Field_CountActiveBoth, KIND_THOUSAND_EYES_RESTRICT) -
            (int32_t)((kind & 0xffff) == KIND_THOUSAND_EYES_RESTRICT);
    if (count > 0 ||
        CALL(Place_HasMark, player, place, KIND_GOBLIN_ELITE_ATTACK_FORCE) != 0 ||
        ((int32_t)CALL(Field_CountActiveBoth, KIND_DRAGON_CAPTURE_JAR) > 0 && spot->face_up &&
         (CALL(Monster_Race, player, place) & 0xffff) == 1)) {
        goto fail;
    }

    if (CALL(Card_IsProhibited, spot->card.id, Card_Serial(spot->card.word)) == 0) {
        return 1;
    }
    if (player != SEATS.viewer) {
        return 0;
    }
    CALL(Hint_Set, 0x10);
    return 0;

fail:
    if (player == SEATS.viewer) {
        CALL(Hint_Set, 0x12);
    }
    return 0;
}

/* face up, not attacked yet, and nothing on the table keeps it back */
GAME_FN(0x56b730, CDECLCALL, uint32_t, Monster_CanAttack, (uint32_t player, uint32_t place, uint32_t arg)) {
    Place *spot = PLACE_OF(player, place);
    uint32_t id = spot->card.id;
    if (id == 0) return 0;
    if (!spot->face_up) return 0;
    if (spot->defense && (uint16_t)CALL(Card_Kind, id) != KIND_TOTAL_DEFENSE_SHOGUN) return 0;
    if (PLAYER_OF(player)->has_attacked >> (place & 31) & 1) return 0;
    return CALL(Monster_MayAttack, player, place, arg);
}

/* nothing on the field holds it back */
GAME_FN(0x56b7d0, CDECLCALL, uint32_t, Monster_MayAttack, (uint32_t player, uint32_t place, uint32_t check_cost)) {
    uint32_t buf[3];
    uint32_t side = player & 1;
    uint32_t index = side * 0x351 + place * 0x24;   /* word offset of this place from Place_Card */
    uint32_t card_word = GAME_VAR(uint32_t, ADDR(Place_Card) + index * 4);
    uint32_t kind_id = card_word & 0xfff;
    uint32_t ignores_spells = CALL(Monster_IgnoresSpells, player, place);
    uint32_t race, attack;
    int32_t count;
    int32_t cost;
    uint32_t kind;

    if (GAME_VAR(uint32_t, ADDR(Place_State) + index * 4) & 0x40000)
        goto fail;

    card_word = GAME_VAR(uint32_t, ADDR(Place_Card) + index * 4);
    if (CALL(Card_IsProhibited, kind_id, ((card_word >> 12) & 1) + ((card_word >> 24) & 0x7f) * 2) != 0) {
        if (player != (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1))
            return 0;
        CALL(Hint_Set, 0x10);
        return 0;
    }

    CALL(Monster_CalcStats, player, place, buf);
    race = ((buf[0] >> 16) & 0xffff) & 0xff;
    attack = buf[1];

    if (ignores_spells == 0) {
        if (CALL(Field_CountActiveBelow, player, KIND_NIGHTMARES_STEELCAGE, 2) != 0) goto fail;
        if (CALL(Field_CountActiveBelow, 1 - player, KIND_NIGHTMARES_STEELCAGE, 2) != 0) goto fail;
        if (CALL(Place_CountAttached, player, place, KIND_EKIBYO_DRAKMORD) != 0) goto fail;
        if (CALL(Place_CountAttached, player, place, KIND_NIGHTMARE_WHEEL) != 0) goto fail;
    }
    if (CALL(Place_CountAttached, player, place, KIND_SHADOW_SPELL) != 0) goto fail;
    if (CALL(Place_CountAttached, player, place, KIND_SPELLBINDING_CIRCLE) != 0) goto fail;
    if (CALL(Place_CountAttached, player, place, KIND_DARK_EYES_ILLUSIONIST) != 0) goto fail;
    if (CALL(Place_CountAttached, player, place, KIND_BLIZZARD_DRAGON) != 0) goto fail;

    if ((int32_t)CALL(Field_CountActiveBoth, KIND_GRAVITY_BIND) > 0) {
        if (((uint16_t)CALL(Card_Level, kind_id)) >= 4) goto fail;
    }
    if ((uint16_t)CALL(Card_Kind, kind_id) == KIND_ZOMBYRA_THE_DARK) {
        if (CALL(Field_CountMonsters, 1 - player) == 0) goto fail;
    }
    kind = (uint16_t)CALL(Card_Kind, kind_id);
    count = (int32_t)CALL(Field_CountActiveBoth, KIND_THOUSAND_EYES_RESTRICT);
    if (count - (int32_t)(kind == KIND_THOUSAND_EYES_RESTRICT) > 0) goto fail;

    if (CALL(Place_HasMark, player, place, KIND_HARPIE_LADY_3) != 0) goto fail;

    if (CALL(Field_CountActiveBoth, KIND_THE_DARK_DOOR) != 0) {
        count = (int32_t)CALL(Player_FindMark, player, KIND_THE_DARK_DOOR);
        if (count >= 0) {
            uint32_t again = GAME_VAR(uint32_t, ADDR(Place_Card) + index * 4);
            uint32_t serial = ((again >> 12) & 1) + ((again >> 24) & 0x7f) * 2;
            uint32_t mark_value = GAME_VAR(uint8_t, ADDR(Player_MarkValue) + (uint32_t)count * 2 + side * 0xd44);
            if (mark_value != serial) goto fail;
        }
    }

    if (check_cost == 0)
        return 1;

    if (ignores_spells == 0) {
        if (CALL(Field_CountActiveBelow, 1 - player, KIND_SWORDS_OF_REVEALING_LIGHT, 3) != 0) goto fail;
        if (CALL(Place_CountAttached, player, place, KIND_PARALYZING_POTION) != 0 && race != 7) goto fail;
        if ((int32_t)CALL(Field_CountActiveBoth, KIND_MESSENGER_OF_PEACE) > 0 && attack >= 1500) goto fail;
        if ((int32_t)CALL(Field_CountActive, 1 - player, KIND_INSECT_BARRIER) > 0 && race == 10) goto fail;
    }

    if (CALL(Race_IsForbidden, race) != 0) goto fail;

    cost = 0;
    kind = (uint16_t)CALL(Card_Kind, kind_id);
    switch (kind) {
    case KIND_DARK_ELF:
        cost = 1000;
        break;
    case KIND_TOON_DARK_MAGICIAN_GIRL:
    case KIND_TOON_GEMINI_ELF:
    case KIND_TOON_SUMMONED_SKULL:
    case KIND_BLUE_EYES_TOON_DRAGON:
        cost = 500;
        break;
    case KIND_PANTHER_WARRIOR:
    case KIND_INSECT_QUEEN:
        if (CALL(Field_CountTributes, player, ((place & 0xff) << 8) | (player & 0xff)) == 0)
            return 0;
        break;
    default:
        break;
    }

    if (ignores_spells == 0) {
        int32_t amount = (int32_t)CALL(Field_CountActive, 1 - player, KIND_GRAVEKEEPERS_SERVANT);
        uint32_t hand_limit = GAME_VAR(uint16_t, ADDR(Player_HandCount) + side * 0xd44) >> 8;
        if ((int32_t)hand_limit < amount) goto fail;
        amount = (int32_t)CALL(Field_CountActiveBoth, KIND_ARCHFIEND_INTERCEPTOR);
        cost = cost + amount * 500;
    }
    if ((int32_t)GAME_VAR(uint16_t, ADDR(Player_LifePoints) + side * 0xd44) > cost)
        return 1;

fail:
    if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1))
        CALL(Hint_Set, 0x13);
    return 0;
}

/* by The Regulation of Tribe: looks for an active one in either player's spell zone; the pointer sits on a
 * Place's state field, so its card lies 0x8c behind it */
GAME_FN(0x56bce0, CDECLCALL, uint32_t, Race_IsForbidden, (uint32_t param)) {
    uint32_t side;
    for (side = 0; side < 2; side++) {
        uint8_t *place = (uint8_t *)ADDR(SpellPlace_State) + (side & 1) * 0x351 * 4;
        int i;
        for (i = 5; i < 10; i++, place += 0x90) {
            if ((FIELD(uint32_t, place, -0x8c) & 0xfff) != 0) {
                uint32_t state = FIELD(uint32_t, place, 0);
                uint32_t flags = FIELD(uint8_t, place, -0x86);
                /* face up, not negated and not on the chain */
                if ((((flags >> 1) & ~(state >> 5) & ~(state >> 1)) & 1) != 0) {
                    uint32_t kind = (uint32_t)CALL(Card_Kind, (uint32_t)(FIELD(uint16_t, place, -0x8c) & 0xfff));
                    if ((uint16_t)kind == KIND_THE_REGULATION_OF_TRIBE && FIELD(uint16_t, place, -0x84) == (uint16_t)param) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/* whether the first one may attack the second one */
GAME_FN(0x56bd80, CDECLCALL, uint32_t, Monster_CanFight, (uint32_t player, uint32_t place, uint32_t other, uint32_t other_place)) {
    Place *attacker = PLACE_OF(player, place);
    Place *defender = PLACE_OF(other, other_place);
    uint32_t a = attacker->card.id;
    uint32_t b = defender->card.id;

    if (b == 0) {
        return 0;
    }
    if ((int16_t)CALL(Card_Kind, b) == KIND_THE_LEGENDARY_FISHERMAN
        && CALL(Terrain_Is, KIND_UMI) != 0
        && defender->face_up
        && CALL(Card_IsProhibited, b, Card_Serial(defender->card.word)) == 0) {
        return 0;
    }
    if (CALL(Monster_IgnoresSpells, player, place) == 0 && (int32_t)CALL(Field_CountAffected, other, KIND_RING_OF_MAGNETISM) > 0) {
        return CALL(Place_CountAffecting, other, other_place, KIND_RING_OF_MAGNETISM);
    }
    if (CALL(Card_IsToon, a) != 0
        && CALL(Card_IsProhibited, a, Card_Serial(attacker->card.word)) == 0
        && CALL(Field_HasActiveToon, other) != 0) {
        if (defender->face_up
            && CALL(Card_IsToon, b) != 0
            && CALL(Card_IsProhibited, b, Card_Serial(defender->card.word)) == 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}

/* whether the monster may attack the player directly: the other side must be unable to block */
GAME_FN(0x56bf20, CDECLCALL, uint32_t, Monster_CanHitPlayer, (uint32_t player, int32_t place)) {
    uint32_t other = ~player & 1;
    for (int32_t i = 0; i < 5; i++) {
        uint32_t id = PLACE_OF(other, i)->card.id;
        if (id == 0) {
            continue;
        }
        if ((uint16_t)CALL(Card_Kind, id) != KIND_THE_LEGENDARY_FISHERMAN) {
            return 0;
        }
        if (CALL(Terrain_Is, KIND_UMI) == 0) {
            return 0;
        }
        if (!PLACE_OF(other, i)->face_up) {
            return 0;
        }
    }
    Place *attacker = PLACE_OF(player, place);
    return (uint16_t)CALL(Card_Kind, attacker->card.id) != KIND_ZOMBYRA_THE_DARK;
}

/* whether the monster attacks the player directly */
GAME_FN(0x56bfd0, CDECLCALL, uint32_t, Monster_AttacksDirectly, (uint32_t player, uint32_t place)) {
    Place *self = PLACE_OF(player, place);
    uint32_t id = self->card.id;

    if (CALL(Card_IsProhibited, id, Card_Serial(self->card.word)) != 0) {
        return 0;
    }

    uint32_t kind = (uint16_t)CALL(Card_Kind, id);

    if (kind < KIND_GOBLIN_BLACK_OPS) {
        switch (kind) {
        case KIND_GEAR_GOLEM_THE_MOVING_FORTRESS:
        case KIND_WATTGIRAFFE:
        case KIND_SONIC_SHOOTER:
        case KIND_JINZO_RETURNER:
        case KIND_SUBMARINEROID:
            return 1;
        default:
            return 0;
        }
    }
    if (kind == KIND_GOBLIN_BLACK_OPS) {
        return 1;
    }

    switch (kind) {
    case KIND_TOON_DARK_MAGICIAN_GIRL:
    case KIND_TOON_GEMINI_ELF:
    case KIND_TOON_SUMMONED_SKULL:
    case KIND_BLUE_EYES_TOON_DRAGON:
        return CALL(Field_HasActiveToon, 1 - player) == 0;
    case KIND_DRILLAGO:
        return CALL(Field_LetsDrillagoPass, 1 - player);
    default:
        return 0;
    }
}

/* marks the monster as attacked; Chthonian Emperor Dragon also loses its ready flag instead */
GAME_FN(0x56c180, CDECLCALL, void, Monster_MarkAttacked, (uint32_t player, int32_t slot)) {
    Place *place = PLACE_OF(player, slot);
    place->position_locked = 1;
    uint32_t id = place->card.id;
    if ((int16_t)CALL(Card_Kind, id) == KIND_CHTHONIAN_EMPEROR_DRAGON && place->ready) {
        place->ready = 0;
        return;
    }
    PLAYER_OF(player)->has_attacked |= 1u << (slot & 31);
}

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

/* The Legendary Fisherman and Aquabizarre under Umi */
GAME_FN(0x56c460, CDECLCALL, uint32_t, Monster_IgnoresSpells, (uint32_t side, int32_t idx)) {
    Place *place = PLACE_OF(side, idx);
    uint32_t card = place->card.id;
    if (card == 0)
        return 0;
    uint32_t id = CALL(Card_Kind, card) & 0xffff;
    if (id != KIND_THE_LEGENDARY_FISHERMAN && id != KIND_DIVINE_DRAGON_AQUABIZARRE)
        return 0;
    if (!CALL(Terrain_Is, KIND_UMI))
        return 0;
    if (idx >= 5)
        return 0;
    if (!place->face_up)
        return 0;
    if (CALL(Card_IsProhibited, card, Card_Serial(place->card.word)))
        return 0;
    return 1;
}

/* Lord of D. keeps dragons from being picked as a target */
GAME_FN(0x56c510, CDECLCALL, uint32_t, Place_CanBeTargeted, (uint32_t side, int32_t idx)) {
    Place *place = PLACE_OF(side, idx);
    if (place->card.id == 0)
        return 0;
    if (place->face_up && idx < 5 && CALL(Field_CountActiveBoth, KIND_LORD_OF_D))
        return (int16_t)CALL(Monster_Race, side, idx) != 1;
    return 1;
}
