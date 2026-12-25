/* Whether a monster can be summoned, and how */
#include "../types/duel.h"

/* a free place, or a tribute that makes one */
GAME_FN(0x5aab30, CDECLCALL, uint32_t, Summon_HasRoom, (uint32_t player, int32_t any_tribute)) {
    if ((int32_t)CALL(Field_FindFreeZone, player) >= 0) return 1;
    for (int32_t place = 0; place <= 4; place++) {
        uint32_t can_tribute;
        if (any_tribute != 0) can_tribute = CALL(Place_CanTribute, player, player, place);
        else can_tribute = CALL(Place_CanTributeForSummon, player, player, place);
        if (can_tribute != 0 && CALL(Zone_IsUsable, player, place) != 0) return 1;
    }
    return 0;
}

/* 1 may be summoned, 0x10 may be set */
GAME_FN(0x5aab90, CDECLCALL, uint32_t, Summon_CheckNormal, (uint32_t player, uint32_t card)) {
    uint32_t may_summon = 1;
    uint32_t may_set = 0x10;
    uint32_t may_summon_itself = 0;

    if ((uint16_t)card == 0) return 0;
    if (CALL(Card_IsMonster, card) == 0) return 0;
    uint32_t kind = card & 0xffff;
    if (CALL(Card_IsProhibited, kind, 0xffffffff) != 0) {
        if (player == SEATS.viewer) CALL(Hint_Set, 0x10);
        return 0;
    }
    if (CALL(Player_CanPayChainEnergy, player, kind) == 0) {
        if (player == SEATS.viewer) CALL(Hint_Set, 0x17);
        return 0;
    }
    if (CALL(Card_IsSpecialSummonOnly, card) != 0) return 0;
    if (CALL(Player_CanNormalSummon, player) == 0) {
        /* Light of Intervention still allows setting */
        if (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) != 0) may_set = 0;
        may_summon = 0;
        if (player == SEATS.viewer) CALL(Hint_Set, 0x11);
    }
    /* Swift Gaia: may be summoned without a tribute as the only card in hand */
    if ((uint16_t)CALL(Card_Kind, card) == KIND_SWIFT_GAIA_THE_FIERCE_KNIGHT) {
        if (PLAYER_OF(player)->hand_count == 1) {
            if (CALL(Field_CountFreeZones, player) != 0) may_summon_itself = may_summon;
        }
    }
    uint32_t level = CALL(Card_Level, card) & 0xffff;
    if (level <= 4) {
        if (CALL(Field_CountFreeZones, player) == 0) {
            if (player == SEATS.viewer) CALL(Hint_Set, 0xb);
            return may_summon_itself;
        }
    } else {
        int32_t tributes = (int32_t)CALL(Field_CountTributesForSummon, player, 0xffffffff);
        int32_t needed = (level <= 6) ? 1 : 2;
        if (tributes < needed) {
            if (player == SEATS.viewer) CALL(Hint_Set, 0);
            return may_summon_itself;
        }
        if (CALL(Summon_HasRoom, player, 0) == 0) {
            if (player == SEATS.viewer) CALL(Hint_Set, 0xb);
            return may_summon_itself;
        }
    }
    return may_summon_itself | (may_set | may_summon);
}

/* shows why the summon is not allowed, but only to the player on this screen */
static void Notify(uint32_t player, uint32_t hint) {
    if (player == SEATS.viewer) CALL(Hint_Set, hint);
}

/* 0xc00 when the card can special summon itself from the hand */
GAME_FN(0x5aae00, CDECLCALL, uint32_t, Summon_CheckSpecial, (uint32_t player, uint32_t card)) {
    if ((uint16_t)card == 0) return 0;
    if (CALL(Card_IsMonster, card) == 0) return 0;
    if ((uint16_t)CALL(Card_Kind, card) != KIND_LA_JINN_THE_MYSTICAL_GENIE_OF_THE_LAMP &&
        CALL(Card_IsProhibited, card & 0xffff, 0xffffffff) != 0) {
        Notify(player, 0x10);
        return 0;
    }
    if (CALL(Player_CanPayChainEnergy, player, card & 0xffff) == 0) {
        Notify(player, 0x17);
        return 0;
    }
    if (CALL(Player_CanSpecialSummon, player) == 0) {
        Notify(player, 0x11);
        return 0;
    }

    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    switch (kind) {
    case KIND_SCARY_MOTH:
    case KIND_GREAT_MOTH:
    case KIND_PERFECTLY_ULTIMATE_GREAT_MOTH:
        if (CALL(Summon_CheckGreatMoth, player, card & 0xffff) == 0) return 0;
        return 0xc00;

    case KIND_KNIGHT_OF_DESTINY:
        if (CALL(Summon_CheckKnightOfDestiny, player) == 0) return 0;
        return 0xc00;

    case KIND_LA_JINN_THE_MYSTICAL_GENIE_OF_THE_LAMP:
        if (CALL(Field_CountFreeZones, player) == 0) return 0;
        if (CALL(Field_CountActiveBoth, KIND_ANCIENT_LAMP) == 0) return 0;
        return 0xc00;

    case KIND_TOON_DARK_MAGICIAN_GIRL ... KIND_TOON_SUMMONED_SKULL:
    case KIND_BLUE_EYES_TOON_DRAGON: {
        if (CALL(Player_HasToonWorld, player) == 0) return 0;
        uint32_t level = CALL(Card_Level, card) & 0xffff;
        if (level <= 4) {
            if (CALL(Field_CountFreeZones, player) != 0) return 0xc00;
        } else {
            int32_t tributes = level <= 6 ? 1 : 2;
            if ((int32_t)CALL(Field_CountTributes, player, 0xffffffff) < tributes) {
                Notify(player, 0);
                return 0;
            }
            if (CALL(Summon_HasRoom, player, 1) != 0) return 0xc00;
        }
        Notify(player, 0xb);
        return 0;
    }

    case KIND_VALKYRION_THE_MAGNA_WARRIOR:
        if (CALL(Summon_CheckValkyrion, player) == 0) return 0;
        return 0xc00;

    case KIND_MASKED_BEAST_DES_GARDIUS:
        if (CALL(Summon_CheckDesGardius, player) == 0) return 0;
        return 0xc00;

    case KIND_THE_FIEND_MEGACYBER: {
        if (CALL(Field_CountFreeZones, player) == 0) return 0;
        int32_t opponent_monsters = (int32_t)CALL(Field_CountMonsters, 1 - player);
        int32_t own_monsters = (int32_t)CALL(Field_CountMonsters, player);
        if (own_monsters + 1 >= opponent_monsters) return 0;
        return 0xc00;
    }

    case KIND_DARK_NECROFEAR ... 0x5ef:
        if (CALL(Summon_CheckBanishing, player, card) == 0) return 0;
        return 0xc00;

    case KIND_GILASAURUS:
        if (CALL(Field_CountFreeZones, player) == 0) return 0;
        return 0xc00;

    default:
        return 0;
    }
}

/* Can Great Moth be special summoned: looks for a Petit Moth whose cocoon is old enough,
 * first among this player's monster zones, then (if there is a free zone) among the other player's */
GAME_FN(0x5ab1a0, CDECLCALL, uint32_t, Summon_CheckGreatMoth, (uint32_t player, uint32_t card_id)) {
    /* an effect standing for the card in this player's hand */
    Effect effect;
    effect.id = (uint16_t)card_id;
    FIELD(uint32_t, &effect, 0x06) = 0;
    FIELD(uint32_t, &effect, 0x0a) = 0;
    FIELD(uint32_t, &effect, 0x0e) = 0;
    FIELD(uint16_t, &effect, 0x12) = 0;
    FIELD(uint32_t, &effect, 0x02) = 0;
    effect.from = (uint16_t)(PLACE_HAND << 1 | (player & 1));

    uint32_t zone;
    for (zone = 0; zone <= 4; zone++) {
        uint32_t spot = ((zone & 0xff) << 8) | (player & 0xff);
        if (CALL(Target_GreatMoth, &effect, spot)) {
            if (CALL(Field_CountFreeZones, player))
                return 1;
            if (CALL(Zone_IsUsable, player, zone))
                return 1;
        }
    }

    if (CALL(Field_CountFreeZones, player)) {
        uint32_t other = (1 - (player & 0xff)) & 0xff;
        for (zone = 0; zone <= 4; zone++) {
            uint32_t spot = ((zone & 0xff) << 8) | (other & 0xff);
            if (CALL(Target_GreatMoth, &effect, spot))
                return 1;
        }
    }

    return 0;
}

/* The three Legendary Knights are summoned together: each one has to be on the table and tributeable. */
GAME_FN(0x5ab280, CDECLCALL, uint32_t, Summon_CheckKnightOfDestiny, (uint32_t player)) {
    uint32_t kinds[3] = { KIND_LEGENDARY_KNIGHT_TIMAEUS, KIND_LEGENDARY_KNIGHT_CRITIAS, KIND_LEGENDARY_KNIGHT_HERMOS };
    int32_t count = (int32_t)CALL(Field_CountFreeZones, player);

    if ((int32_t)CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) > 0)
        return 0;

    for (int32_t n = 0; n < 3; n++) {
        uint32_t cardId = CALL(Card_FromKind, (uint16_t)kinds[n]) & 0xffff;
        int own_found = 0;
        uint32_t own_card = ADDR(Place_Card) + (player & 1) * 0xd44;
        int32_t place;

        for (place = 0; place <= 4; place++) {
            uint32_t id = *(uint32_t *)(own_card + (uint32_t)place * 0x90) & 0xfff;
            if (id == cardId) {
                if (CALL(Place_CanTribute, player, player, place) != 0) {
                    own_found = 1;
                    if (CALL(Zone_IsUsable, player, place) != 0)
                        count++;
                }
            }
        }

        uint32_t foe_flags = ADDR(Place_Flags) + (~player & 1) * 0xd44;
        int foe_found = 0;

        for (place = 0; place <= 4; place++) {
            uint32_t id = *(uint32_t *)((foe_flags - 6) + (uint32_t)place * 0x90) & 0xfff;
            if (id == cardId) {
                if (CALL(Place_CanTribute, player, 1 - player, place) != 0) {
                    if (*(uint8_t *)(foe_flags + (uint32_t)place * 0x90) & 2) {
                        foe_found = 1;
                        break;
                    }
                }
            }
        }

        if (!foe_found && !own_found)
            return 0;
    }

    return count != 0;
}

GAME_FN(0x5ab3f0, CDECLCALL, uint32_t, Summon_CheckValkyrion, (uint32_t player)) {
    static const uint32_t ids[3] = { 0x2e1, 0x2f4, 0x320 };
    int32_t count;
    uint32_t k;

    count = (int32_t)CALL(Field_CountFreeZones, player);
    if ((int32_t)CALL(Field_CountActiveBoth, 0x58a) > 0)
        return 0;

    for (k = 0; k < 3; k++) {
        uint32_t id = ids[k];
        uint32_t cardId = CALL(Card_FromKind, (uint32_t)(uint16_t)id) & 0xffffu;
        uint32_t baseA = ADDR(Place_Card) + (player & 1u) * 0xd44u;
        uint32_t baseB = ADDR(Place_Card) + ((1u - (player & 1u)) & 1u) * 0xd44u;
        uint32_t flag = 0;
        uint32_t i;

        for (i = 0; i < 5; i++) {
            uint32_t addr = baseA + i * 0x90u;
            if ((*(volatile uint32_t *)addr & 0xfffu) == cardId) {
                if (CALL(Place_CanTribute, player, player, i) != 0) {
                    flag = 1;
                    if (CALL(Zone_IsUsable, player, i) != 0)
                        count++;
                }
            }
        }
        for (i = 0; i < 5; i++) {
            uint32_t addr = baseB + i * 0x90u;
            if ((*(volatile uint32_t *)addr & 0xfffu) == cardId) {
                if (CALL(Place_CanTribute, player, 1u - player, i) != 0) {
                    if (*(volatile uint8_t *)(addr + 6u) & 2u) {
                        flag = 1;
                        break;
                    }
                }
            }
        }
        if (CALL(Hand_CountKind, player, id) == 0 && flag == 0)
            return 0;
    }
    return count != 0 ? 1u : 0u;
}

/* Des Gardius is summoned with Grand Tiki Elder or Melchid as one of its two tributes. */
GAME_FN(0x5ab580, CDECLCALL, uint32_t, Summon_CheckDesGardius, (uint32_t player)) {
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_MASK_OF_RESTRICT) > 0)
        return 0;

    if ((int32_t)CALL(Field_CountTributes, player, 0xffffffff) < 2)
        return 0;

    for (uint32_t side = 0; side < 2; side++) {
        uint32_t owner = side ^ player;

        for (uint32_t place = 0; place < 5; place++) {
            if (!CALL(Place_CanTribute, player, owner, place))
                continue;
            uint32_t kind = CALL(Card_Kind, PLACE_OF(owner, place)->card.id) & 0xffff;
            if (kind == KIND_GRAND_TIKI_ELDER || kind == KIND_MELCHID_THE_FOUR_FACE_BEAST)
                return 1;
        }
    }

    return 0;
}

/* the ones that banish monsters from the graveyard, like Dark Necrofear */
GAME_FN(0x5ab640, CDECLCALL, uint32_t, Summon_CheckBanishing, (uint32_t player, uint32_t kind)) {
    uint32_t has_mark = CALL(Player_HasMark, player, KIND_SPIRIT_ELIMINATION);
    if (CALL(Player_CanSpecialSummon, player) == 0)
        return 0;
    if (CALL(Player_CanBanishGrave, player) == 0)
        return 0;
    if (CALL(Field_CountFreeZones, player) == 0 && has_mark == 0)
        return 0;

    uint16_t wanted_kind = (uint16_t)CALL(Card_Kind, kind);
    int32_t need;
    if (wanted_kind == KIND_DARK_NECROFEAR)
        need = 3;
    else if (wanted_kind == KIND_BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING)
        need = 2;
    else
        need = 1;

    if (has_mark != 0) {
        const uint8_t *zones = (const uint8_t *)(ADDR(Place_Card) + (player & 1u) * 0xd44u);
        for (int place = 0; place < 5; place++) {
            const uint8_t *zone = zones + (uint32_t)place * 0x90u;
            if ((*(const uint32_t *)zone & 0xfffu) != 0) {
                uint16_t banish_kind = (uint16_t)CALL(Card_Kind, kind);
                uint32_t fits;
                if (banish_kind == KIND_DARK_NECROFEAR) {
                    fits = ((uint16_t)CALL(Monster_Race, player, (uint32_t)place) == 3);
                } else {
                    uint16_t monster_attr = (uint16_t)CALL(Monster_Attribute, player, (uint32_t)place);
                    uint16_t card_attr = (uint16_t)CALL(Card_Attribute, kind);
                    fits = (monster_attr == card_attr);
                }
                if (fits != 0) {
                    need--;
                    if (need == 0)
                        return 1;
                }
            }
        }
        return 0;
    }

    uint32_t selected_kind = CALL(Card_Kind, kind);
    uint32_t found = CALL(Selection_Build, player, selected_kind, 0);
    return ((int32_t)found >= need) ? 1 : 0;
}

GAME_FN(0x5ab7a0, CDECLCALL, uint32_t, Card_CanSummonItself, (uint32_t idx)) {
    uint32_t id = CALL(Card_Kind, idx) & 0xffff;

    if (id <= 0x34d) {
        if (id == 0x34d) return 1;

        if (id <= 0x175) {
            if (id == 0x175) return 1;
            if (id < 0x37) return 0;
            if (id <= 0x38) return 1;
            if (id == 0x42) return 1;
            return 0;
        }

        if (id < 0x2d6) return 0;
        if (id <= 0x2d8) return 1;
        if (id == 0x2fe) return 1;
        return 0;
    }

    if (id > 0x546) {
        if (id < 0x5ea) return 0;
        if (id <= 0x5f0) return 1;
        return 0;
    }

    if (id == 0x546) return 1;
    if (id == 0x4b2) return 1;
    if (id == 0x4e9) return 1;
    return 0;
}
