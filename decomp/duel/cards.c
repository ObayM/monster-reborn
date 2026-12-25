/* What kind of card it is, finding a card by its number */
#include "../cards.h"

/* forgets how the card got where it is */
GAME_FN(0x5674a0, CDECLCALL, void, Card_ForgetHistory, (Card *card)) {
    card->word &= 0xff07bfff;
}

/* Harpie Lady and Cyber Harpie Lady count as one, and so on */
GAME_FN(0x5674e0, CDECLCALL, uint32_t, Card_SameName, (uint32_t a, uint32_t b)) {
    uint16_t first = (uint16_t)CALL(Card_Kind, a);
    uint16_t second = (uint16_t)CALL(Card_Kind, b);

    if (first >= KIND_BLUE_EYES_BABY_DRAGON) first = (uint16_t)(first - 2000);
    if (second >= KIND_BLUE_EYES_BABY_DRAGON) second = (uint16_t)(second - 2000);

    if (first == second) return 1;

    if (first == KIND_DARK_MAGICIAN || first == KIND_SKILLED_DARK_MAGICIAN)
        return (second == KIND_DARK_MAGICIAN || second == KIND_SKILLED_DARK_MAGICIAN) ? 1 : 0;
    if (first == KIND_KURIBOH || first == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE)
        return (second == KIND_KURIBOH || second == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE) ? 1 : 0;
    if (first == KIND_HARPIE_LADY || first == KIND_CYBER_HARPIE_LADY)
        return (second == KIND_HARPIE_LADY || second == KIND_CYBER_HARPIE_LADY) ? 1 : 0;
    if (first == KIND_POLYMERIZATION || first == KIND_SUPER_POLYMERIZATION)
        return (second == KIND_POLYMERIZATION || second == KIND_SUPER_POLYMERIZATION) ? 1 : 0;
    if (first == 0x4dd || first == KIND_SCAPEGOAT)
        return (second == 0x4dd || second == KIND_SCAPEGOAT) ? 1 : 0;

    return 0;
}

GAME_FN(0x5675c0, CDECLCALL, void, Card_Copy, (Card *dst, Card *src)) {
    dst->word = src->word;
}

GAME_FN(0x5675d0, CDECLCALL, void, Card_Swap, (Card *a, Card *b)) {
    Card t = *a;
    *a = *b;
    *b = t;
}

GAME_FN(0x5675f0, CDECLCALL, uint32_t, Card_IsToon, (uint32_t card)) {
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    return (kind >= KIND_TOON_DARK_MAGICIAN_GIRL && kind <= KIND_TOON_SUMMONED_SKULL) ||
           kind == KIND_BLUE_EYES_TOON_DRAGON;
}

/* whether this monster has an effect that triggers when it is flipped face up */
GAME_FN(0x567620, CDECLCALL, uint32_t, Card_HasFlipEffect, (uint32_t card, int32_t option)) {
    uint16_t kind = (uint16_t)CALL(Card_Kind, card);

    if (kind > KIND_HIROS_SHADOW_SCOUT) {
        if (kind > KIND_RIGRAS_LEEVER) {
            switch (kind) {
            case KIND_GRAVEKEEPERS_SPY:
            case KIND_BITE_SHOES:
            case KIND_BROTHERHOOD_OF_THE_FIRE_FIST_BEAR:
            case KIND_4_STARRED_LADYBUG_OF_DOOM:
            case KIND_LADY_ASSAILANT_OF_FLAMES:
            case KIND_FIRE_SORCERER:
            case KIND_SUMMONER_OF_ILLUSIONS:
            case KIND_TORNADO_BIRD:
            case KIND_WROUGHTWEILER:
                return 1;
            default:
                return 0;
            }
        }
        if (kind >= KIND_SLATE_WARRIOR)     /* 0x4e6 to 0x4e8, 0x4e7 has no kind name */
            return 1;
        if (kind <= KIND_THE_STERN_MYSTIC) {
            if (kind == KIND_THE_STERN_MYSTIC)
                return 1;
            switch (kind) {
            case KIND_MUTANT_MINDMASTER:
                return option != 1;
            case KIND_DARK_EYES_ILLUSIONIST:
            case KIND_JIGEN_BAKUDAN:
            case KIND_PARASITE_PARACIDE:
                return 1;
            default:
                return 0;
            }
        }
        if (kind == KIND_CYBER_JAR || kind == KIND_SPEAR_CRETIN || kind == KIND_MORPHING_JAR_2)
            return 1;
        return 0;
    }
    if (kind == KIND_HIROS_SHADOW_SCOUT)
        return 1;
    if (kind > KIND_BROTHERHOOD_OF_THE_FIRE_FIST_GORILLA) {
        switch (kind) {
        case KIND_NEEDLE_BALL:
        case KIND_OLD_VINDICTIVE_MAGICIAN:
        case KIND_SKELENGEL:
        case KIND_EVILSWARM_HRAESVELG:
        case KIND_NEEDLE_WORM:
        case KIND_WEATHER_REPORT:
        case KIND_TIGER_DRAGON:
        case KIND_MORPHING_JAR:
        case KIND_PENGUIN_SOLDIER:
            return 1;
        default:
            return 0;
        }
    }
    if (kind == KIND_BROTHERHOOD_OF_THE_FIRE_FIST_GORILLA)
        return 1;
    if (kind > KIND_TRAP_MASTER) {
        if (kind == KIND_BOWGANIAN || kind == KIND_MAGICIAN_OF_FAITH || kind == KIND_THE_IMMORTAL_OF_THUNDER)
            return 1;
        return 0;
    }
    if (kind == KIND_TRAP_MASTER)
        return 1;
    switch (kind) {
    case KIND_DRAGON_PIPER:
    case KIND_CASTLE_OF_DARK_ILLUSIONS:
    case KIND_TOY_MAGICIAN:
    case KIND_MASK_OF_DARKNESS:
    case KIND_BIG_EYE:
        return 1;
    default:
        return 0;
    }
}

GAME_FN(0x567990, CDECLCALL, uint32_t, Card_IsEffectMonster, (uint32_t card)) {
    if ((uint16_t)CALL(Card_Type, card) >= TYPE_TRAP) return 0;
    uint32_t is_effect = (uint16_t)CALL(Card_Frame, card) == 1;
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    if (kind == KIND_RELINQUISHED || kind == KIND_DRILLAGO ||
        kind == KIND_CHIMERA_THE_FLYING_MYTHICAL_BEAST || kind == KIND_THOUSAND_EYES_RESTRICT ||
        kind == KIND_THE_LAST_WARRIOR_FROM_ANOTHER_PLANET)
        is_effect = 1;
    return is_effect;
}

/* TRUE for monsters that can only be special summoned: fusion and ritual monsters, and a few named ones */
GAME_FN(0x567a00, CDECLCALL, uint32_t, Card_IsSpecialSummonOnly, (uint32_t card)) {
    if ((uint16_t)CALL(Card_Type, card) >= TYPE_TRAP) return 0;
    uint32_t frame = CALL(Card_Frame, card) & 0xffff;
    if (frame == 0) return 0;
    if (frame > 1 && frame <= 3) return 1;
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    if (kind <= KIND_TOON_SUMMONED_SKULL) {
        if (kind >= KIND_TOON_DARK_MAGICIAN_GIRL) return 1;
        if (kind == KIND_SILENT_MAGICIAN_LV8) return 1;
        if (kind < KIND_SILENT_MAGICIAN_LV8) {
            switch (kind) {
            case KIND_SCARY_MOTH: case KIND_GREAT_MOTH:
            case KIND_HARPIE_LADY_SISTERS: case KIND_PERFECTLY_ULTIMATE_GREAT_MOTH:
                return 1;
            default:
                return 0;
            }
        }
        if (kind == KIND_KNIGHT_OF_DESTINY || kind == KIND_METALZOA) return 1;
        return 0;
    }
    if (kind > KIND_DARK_SAGE) {
        if (kind == KIND_MASKED_BEAST_DES_GARDIUS) return 1;
        if (kind > KIND_BAZOO_THE_SOUL_EATER && kind <= KIND_TEMPEST_DRAGON_RULER_OF_STORMS) return 1;
        return 0;
    }
    if (kind == KIND_DARK_SAGE || kind == KIND_RED_EYES_BLACK_METAL_DRAGON ||
        kind == KIND_BLUE_EYES_TOON_DRAGON || kind == KIND_VALKYRION_THE_MAGNA_WARRIOR) return 1;
    return 0;
}

/* a fusion monster: its type is still a monster's race and its frame says fusion */
GAME_FN(0x567ad0, CDECLCALL, uint32_t, Card_IsFusion, (uint32_t value)) {
    uint16_t type = TYPE(value);
    if (type >= TYPE_TRAP) {
        return 0;
    }
    return (uint16_t)CALL(Card_Frame, value) == 2;
}

/* equip cards and the traps that work like one */
GAME_FN(0x567b00, CDECLCALL, uint32_t, Card_StaysOnMonster, (uint32_t id))
{
    switch (KIND(id)) {
    case KIND_LEGENDARY_SWORD ... KIND_CYBER_SHIELD:
    case KIND_MYSTICAL_MOON:
    case KIND_MALEVOLENT_NUZZLER ... KIND_POWER_OF_KAISHIN:
    case KIND_KUNAI_WITH_CHAIN:
    case KIND_LEVEL_UP:
    case KIND_SALAMANDRA:
    case KIND_MEGAMORPH:
    case KIND_METALMORPH:
    case KIND_BRIGHT_CASTLE:
    case KIND_7_COMPLETED:
    case KIND_BURNING_SPEAR:
    case KIND_GUST_FAN:
    case KIND_SWORD_OF_DEEP_SEATED:
    case KIND_GERM_INFECTION:
    case KIND_PARALYZING_POTION:
    case KIND_RING_OF_MAGNETISM:
    case KIND_STIM_PACK:
    case KIND_SNATCH_STEAL:
    case KIND_SWORD_OF_DRAGONS_SOUL:
    case KIND_FAIRY_METEOR_CRUSH:
    case KIND_NIGHTMARE_WHEEL:
    case KIND_MASK_OF_BRUTALITY:
    case KIND_LIGHTNING_BLADE:
    case KIND_SCROLL_OF_BEWITCHMENT ... KIND_MAGE_POWER:
    case KIND_CYCLON_LASER:
    case KIND_EKIBYO_DRAKMORD:
    case KIND_DRAGONIC_ATTACK:
        return 1;
    }
    return 0;
}

/* whether the card's effect picks a monster on the table as its target */
GAME_FN(0x567c90, CDECLCALL, uint32_t, Effect_TargetsMonster, (uint8_t *card))
{
    if (CALL(Card_StaysOnMonster, EFFECT_ID(card)))
        return KIND(EFFECT_ID(card)) != KIND_KUNAI_WITH_CHAIN || FIELD(uint16_t, card, 10) != 2;
    switch (KIND(EFFECT_ID(card))) {
    case KIND_STOP_DEFENSE:
    case KIND_SPELLBINDING_CIRCLE:
    case KIND_HOUSE_OF_ADHESIVE_TAPE:
    case KIND_EATGABOON:
    case KIND_ACID_TRAP_HOLE:
    case KIND_RING_OF_DESTRUCTION:
    case KIND_NEGATE_ATTACK:
    case KIND_CHAIN_DESTRUCTION:
    case KIND_MAGIC_ARM_SHIELD:
    case KIND_TRAP_HOLE:
    case KIND_REINFORCEMENTS:
    case KIND_CASTLE_WALLS:
    case KIND_TRIBUTE_TO_THE_DOOMED:
    case KIND_CHANGE_OF_HEART:
    case KIND_ENEMY_CONTROLLER:
    case KIND_DARKNESS_APPROACHES:
    case KIND_FAIRYS_HAND_MIRROR:
    case KIND_RUSH_RECKLESSLY:
    case KIND_THE_RELIABLE_GUARDIAN:
    case KIND_SNAKE_FANG:
    case KIND_ENCHANTED_JAVELIN:
    case KIND_NOBLEMAN_OF_CROSSOUT:
    case KIND_SEBEKS_BLESSING:
    case KIND_THOUSAND_KNIVES:
    case KIND_MAGIC_CYLINDER:
    case KIND_SOUL_EXCHANGE:
    case KIND_SHADOW_SPELL:
    case KIND_MAKIU:
    case KIND_MICHIZURE:
    case KIND_MONSTER_RECOVERY:
    case KIND_SHIFT:
    case KIND_INTERDIMENSIONAL_MATTER_TRANSPORTER:
    case KIND_SHADOW_OF_EYES:
    case KIND_MASK_OF_WEAKNESS:
    case KIND_JAM_DEFENDER:
    case KIND_OFFERINGS_TO_THE_DOOMED:
    case KIND_COLLECTED_POWER:
    case KIND_DEAL_OF_PHANTOM:
    case KIND_DE_FUSION:
        return 1;
    }
    return 0;
}

/* spells that change one player's life, hand or deck */
GAME_FN(0x567f80, CDECLCALL, uint32_t, Card_TargetsPlayer, (uint32_t id))
{
    switch (KIND(id)) {
    case KIND_MOOYAN_CURRY ... KIND_OOKAZI:
    case KIND_GRACEFUL_CHARITY:
    case KIND_MESMERIC_CONTROL:
    case KIND_BLUE_MEDICINE:
    case KIND_RAIMEI:
    case KIND_POT_OF_GREED:
    case KIND_THE_INEXPERIENCED_SPY:
    case KIND_THE_CHEERFUL_COFFIN:
    case KIND_RESTRUCTER_REVOLUTION:
    case KIND_CONFISCATION:
    case KIND_DELINQUENT_DUO:
    case KIND_THE_FORCEFUL_SENTRY:
        return 1;
    }
    return 0;
}

/* the player can use its effect while it lies face up */
GAME_FN(0x568030, CDECLCALL, uint32_t, Card_HasFieldEffect, (uint32_t idx)) {
    switch (KIND(idx)) {
    case KIND_TIME_WIZARD:
    case KIND_RED_EYES_B_DRAGON:
    case KIND_CATAPULT_TURTLE:
    case KIND_JURRAC_TYRANNUS:
    case KIND_LEGENDARY_KNIGHT_TIMAEUS:
    case KIND_LEGENDARY_KNIGHT_CRITIAS:
    case KIND_LEGENDARY_KNIGHT_HERMOS:
    case KIND_ZOA:
    case KIND_MONSTER_EYE:
    case KIND_BLAST_JUGGLER:
    case KIND_CYBER_STEIN:
    case KIND_THE_CLAW_OF_HERMOS:
    case KIND_GALE_DOGRA:
    case KIND_CANNON_SOLDIER:
    case KIND_MILLA_THE_TEMPORAL_MAGICIAN:
    case KIND_LEVEL_UP:
    case KIND_RELINQUISHED:
    case KIND_BARREL_DRAGON:
    case KIND_VALKYRION_THE_MAGNA_WARRIOR:
    case KIND_ULTIMATE_OFFERING:
    case KIND_THE_EYE_OF_TIMAEUS:
    case KIND_INSPECTION:
    case KIND_TYPE_ZERO_MAGIC_CRUSHER:
    case KIND_THOUSAND_EYES_RESTRICT:
    case KIND_JAM_DEFENDER:
    case KIND_LADY_PANTHER:
    case KIND_SUPER_CONDUCTOR_TYRANNO:
    case KIND_CRIMSON_SENTRY:
    case KIND_EMPEROR_SEM:
    case KIND_HYSTERIC_FAIRY:
    case KIND_THE_FORGIVING_MAIDEN:
    case KIND_VANITYS_FIEND:
    case KIND_BAZOO_THE_SOUL_EATER:
    case KIND_BREAKER_THE_MAGICAL_WARRIOR:
    case KIND_SKULL_LAIR:
    case KIND_FUSION_GATE:
        return 1;
    }
    return 0;
}

/* the player can use its effect from the hand */
GAME_FN(0x5682d0, CDECLCALL, uint32_t, Card_HasHandEffect, (uint32_t idx)) {
    uint32_t kind = KIND(idx);
    if (kind > KIND_THUNDER_DRAGON) {
        return kind == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE;
    }
    if (kind == KIND_KURIBOH || kind == KIND_COCOON_OF_EVOLUTION || kind == KIND_THUNDER_DRAGON) {
        return 1;
    }
    return 0;
}

/* returns 1 if the card is one of a specific set of kinds, else 0 */
GAME_FN(0x568310, CDECLCALL, uint32_t, Card_IsInSet, (uint32_t idx)) {
    uint32_t kind = KIND(idx);
    if (kind == KIND_LADY_PANTHER) return 1;
    if (kind > KIND_LADY_PANTHER) {
        switch (kind) {
        case KIND_CRIMSON_SENTRY:
        case KIND_EMPEROR_SEM:
        case KIND_THE_FORGIVING_MAIDEN:
        case KIND_FUSION_GATE:
            return 1;
        default:
            return 0;
        }
    }
    if (kind == KIND_LEVEL_UP || kind == KIND_RED_EYES_B_DRAGON || kind == KIND_ZOA) return 1;
    if (kind > KIND_LEVEL_UP) return kind == KIND_VALKYRION_THE_MAGNA_WARRIOR;
    return 0;
}

/* checks whether a card's kind is in one of a few hardcoded sets, picked by the mode */
GAME_FN(0x5683f0, CDECLCALL, uint32_t, Card_CheckIdSet, (uint32_t card, uint32_t mode)) {
    uint16_t id = (uint16_t)CALL(Card_Kind, card);

    if (id > 0x5f5) {
        if (id == KIND_RIRYOKU_FIELD) return 1;
    } else {
        if (id == KIND_BREAKER_THE_MAGICAL_WARRIOR) return 1;
        if (id >= KIND_SOLEMN_JUDGMENT) {
            if (id <= KIND_SEVEN_TOOLS_OF_THE_BANDIT) return 1;
            if (id == KIND_MAGIC_DRAIN) return 1;
        }
    }

    switch (mode) {
    case 0xd:
        id = (uint16_t)CALL(Card_Kind, card);
        if (id < KIND_LEGENDARY_KNIGHT_TIMAEUS) return 0;
        if (id <= KIND_LEGENDARY_KNIGHT_HERMOS) return 1;
        return id == KIND_DESTRUCTION_PUNCH;
    case 0xe:
        id = (uint16_t)CALL(Card_Kind, card);
        if (id == KIND_NUMINOUS_HEALER) return 1;
        if (id == KIND_SEBEKS_BLESSING) return 1;
        if (id == KIND_ATTACK_AND_RECEIVE) return 1;
        return 0;
    case 0x13:
        id = (uint16_t)CALL(Card_Kind, card);
        if (id > KIND_AQUA_CHORUS) {
            if (id > KIND_LIMITER_REMOVAL) {
                if (id == KIND_MASK_OF_WEAKNESS) return 1;
                if (id == KIND_DEAL_OF_PHANTOM) return 1;
                return 0;
            }
            if (id == KIND_LIMITER_REMOVAL) return 1;
            if (id >= KIND_GRACEFUL_DICE) {
                if (id <= KIND_SKULL_DICE) return 1;
                if (id == KIND_SHADOW_SPELL) return 1;
                return 0;
            }
            return 0;
        }
        if (id == KIND_AQUA_CHORUS) return 1;
        if (id > KIND_CASTLE_WALLS) {
            if (id < KIND_RUSH_RECKLESSLY) return 0;
            if (id <= KIND_THE_RELIABLE_GUARDIAN) return 1;
            if (id == KIND_SNAKE_FANG) return 1;
            return 0;
        }
        if (id >= KIND_REINFORCEMENTS) return 1;
        if (id == KIND_KUNAI_WITH_CHAIN) return 1;
        if (id == KIND_METALMORPH) return 1;
        if (id == KIND_REVERSE_TRAP) return 1;
        return 0;
    case 0x15:
        id = (uint16_t)CALL(Card_Kind, card);
        if (id == KIND_TIME_MACHINE) return 1;
        return id == KIND_MICHIZURE;
    default:
        return 0;
    }
}

/* the usual monsters that can stand in for any fusion material */
GAME_FN(0x568580, CDECLCALL, uint32_t, Card_IsFusionSubstitute, (uint32_t card)) {
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    if ((int32_t)kind <= 0x10c) {
        if (kind == KIND_VERSAGO_THE_DESTROYER || kind == KIND_GODDESS_WITH_THE_THIRD_EYE
            || kind == KIND_ELEMENTAL_HERO_PRISMA)
            return 1;
        return 0;
    }
    if (kind == KIND_PROTO_CYBER_DRAGON)
        return 1;
    return 0;
}

/* the Spirit Messages can never be played, and nothing can while Cold Wave's mark is on or Prohibition names it */
GAME_FN(0x5685c0, CDECLCALL, uint32_t, Card_IsUnplayable, (uint32_t card)) {
    uint16_t id = (uint16_t)CALL(Card_Kind, card);

    if (id >= KIND_SPIRIT_MESSAGE_I && id <= KIND_SPIRIT_MESSAGE_L) return 1;
    if (CALL(Player_HasMark, 0, KIND_COLD_WAVE) != 0) return 1;

    return CALL(Card_IsProhibited, card, 0xffffffff);
}

/* the serial number that tells a card word apart: twice the copy number, plus the owner bit */
static uint32_t Card_WordSerial(uint32_t word) {
    return ((word >> 12) & 1) + ((word >> 24) & 0x7f) * 2;
}

/* finds where the card with this serial number lies: the player, where it lies, and in a pile its index.
 * 0x1000 if it is nowhere */
GAME_FN(0x5687d0, CDECLCALL, uint32_t, Card_FindLocation, (int32_t key)) {
    uint32_t serial = (uint32_t)key;
    uint32_t player, place;

    /* the eleven places on the table */
    for (player = 0; player < 2; player++) {
        uint32_t *word = (uint32_t *)(ADDR(Place_Card) + (player & 1) * 0xd44);
        for (place = 0; place <= 10; place++, word += 0x24) {
            uint32_t card = *word;
            if ((card & 0xfff) != 0 && Card_WordSerial(card) == serial)
                return ((place & 0xff) << 8) | (player & 0xff);
        }
    }

    /* the piles, in this order. Player_GraveCount holds the graveyard's count in its low byte and the
     * fusion pile's in its high byte, the high byte over Player_HandCount is the deck's */
    for (player = 0; player < 2; player++) {
        uint32_t base = (player & 1) * 0xd44;
        uint16_t pile_counts = *(uint16_t *)(ADDR(Player_GraveCount) + base);
        uint32_t *word;
        int32_t count, index;

        count = pile_counts & 0xff;
        word = (uint32_t *)(ADDR(Player_Grave) + base);
        for (index = 0; index < count; index++, word++)
            if (Card_WordSerial(*word) == serial)
                return ((uint32_t)(index & 0xffff) << 16) | (player & 0xff) | PLACE_GRAVE << 8;

        count = *(uint8_t *)(ADDR(Player_BanishedCount) + base);
        word = (uint32_t *)(ADDR(Player_Banished) + base);
        for (index = 0; index < count; index++, word++)
            if (Card_WordSerial(*word) == serial)
                return ((uint32_t)(index & 0xffff) << 16) | (player & 0xff) | PLACE_BANISHED << 8;

        count = (*(uint16_t *)(ADDR(Player_HandCount) + base)) >> 8;
        word = (uint32_t *)(ADDR(Player_Deck) + base);
        for (index = 0; index < count; index++, word++)
            if (Card_WordSerial(*word) == serial)
                return ((uint32_t)(index & 0xffff) << 16) | (player & 0xff) | PLACE_DECK << 8;

        count = pile_counts >> 8;
        word = (uint32_t *)(ADDR(Player_Fusion) + base);
        for (index = 0; index < count; index++, word++)
            if (Card_WordSerial(*word) == serial)
                return ((uint32_t)(index & 0xffff) << 16) | (player & 0xff) | PLACE_FUSION << 8;
    }

    /* the hands, checked after the piles */
    for (player = 0; player < 2; player++) {
        uint32_t base = (player & 1) * 0xd44;
        int32_t count = *(uint8_t *)(ADDR(Player_HandCount) + base);
        uint32_t *word = (uint32_t *)(ADDR(Player_Hand) + base);
        for (int32_t index = 0; index < count; index++, word++)
            if (Card_WordSerial(*word) == serial)
                return ((uint32_t)(index & 0xffff) << 16) | (player & 0xff) | PLACE_HAND << 8;
    }

    /* the two copies the fight keeps: the attacker, then its target */
    {
        uint32_t *word = (uint32_t *)ADDR(Battle_AttackerCard);
        uint32_t which = 0;
        while ((int32_t)(uintptr_t)word < ADDR(Battle_TargetCount)) {
            if (Card_WordSerial(*word) == serial) {
                uint32_t state = Battle_State & 0xffff;
                uint32_t spot_player, spot;
                if (which == 0) {
                    spot_player = state & 1;
                    spot = state >> 8;
                } else {
                    spot_player = (state >> 1) & 1;
                    spot = state >> 11;
                }
                spot &= 7;
                return 0xffff0000 | (spot << 8) | spot_player;
            }
            word += 0x24;
            which++;
        }
    }
    return 0x1000;
}

/* the id of the card with this serial number, wherever it lies */
GAME_FN(0x568b90, CDECLCALL, uint32_t, Card_IdFromSerial, (uint32_t serial)) {
    uint32_t location = CALL(Card_FindLocation, serial);
    if (location == 0x1000) {
        return 0;
    }
    return CALL(Card_IdAt, location & 0xff, (location >> 8) & 0xff, (int32_t)(location >> 16)) & 0xffff;
}

/* cards that can only be special summoned need to have been once */
GAME_FN(0x568bd0, CDECLCALL, uint32_t, Card_CanBeRevived, (Card *card)) {
    if (CALL(Card_IsSpecialSummonOnly, card->word & 0xfff) != 0) {
        return card->was_summoned;
    }
    return 1;
}
