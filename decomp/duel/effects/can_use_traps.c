/* When answers and more spells and traps can be used */
#include "../../types/duel.h"

/* Gust, Driving Snow and Major Riot: traps that answer when a card leaves a zone */
GAME_FN(0x581790, CDECLCALL, uint32_t, CanUse_WhenCardLost, (Effect *effect, Effect *cause, uint32_t part)) {
    if (part != 0) {
        return 0;
    }
    if ((effect->from & 0xfc0) != 0x700) {
        return 0;
    }
    uint32_t value = effect->value;
    uint32_t player = effect->player;
    if (((value >> 17) & 1) == player) {
        return 0;
    }
    if (((value >> 8) & 1) != player) {
        return 0;
    }
    uint32_t lost = CALL(Card_IdFromSerial, value & 0xff);
    uint32_t kind = CALL(Card_Kind, (lost & 0xffff0000u) | effect->id) & 0xffff;
    switch (kind) {
    case KIND_GUST:
        if ((value & 0x1e00) < 0xa00) {
            return 0;
        }
        if ((uint16_t)CALL(Card_Type, lost) == TYPE_TRAP) {
            return 0;
        }
        break;
    case KIND_DRIVING_SNOW:
        if ((value & 0x1e00) < 0xa00) {
            return 0;
        }
        if ((uint16_t)CALL(Card_Type, lost) != TYPE_TRAP) {
            return 0;
        }
        break;
    case KIND_MAJOR_RIOT:
        if ((value & 0x1e00) >= 0xa00) {
            return 0;
        }
        if (CALL(Card_IsMonster, lost) == 0) {
            return 0;
        }
        return (value & 0x3c0000) == 0x2c0000;
    default:
        return 0;
    }
    if (value & 0x400000) {
        return 0;
    }
    return (value & 0x3c0000) == 0x380000;
}

/* World Suppression, Numinous Healer and other traps that wait for one thing */
GAME_FN(0x5818c0, CDECLCALL, uint32_t, CanUse_OnTrigger,
        (Effect *effect, Effect *cause, uint32_t part))
{
    uint8_t value_low;
    uint32_t kind;
    uint16_t from;
    uint32_t trigger;

    value_low = FIELD(uint8_t, effect, 0x10);
    if (part != 0) {
        return 0;
    }

    kind = CALL(Card_Kind, (uint32_t)effect->id) & 0xffffu;
    if (kind - KIND_ARMORED_GLASS > 0xa8u) {
        return 0;
    }

    switch (kind) {
    case KIND_ARMORED_GLASS:
        return (effect->from & 0xfc0u) == 0x680u;

    case KIND_WORLD_SUPPRESSION:
        if (cause != NULL &&
            ((uint16_t)CALL(Card_Type, (uint32_t)cause->id)) == TYPE_SPELL &&
            ((uint16_t)CALL(Card_SpellIcon, (uint32_t)cause->id)) == 2u) {
            return 1;
        }
        return 0;

    case KIND_MYSTIC_PROBE:
        if (cause == NULL) {
            return 0;
        }
        if (((uint16_t)CALL(Card_Type, (uint32_t)cause->id)) != TYPE_SPELL) {
            return 0;
        }
        return ((uint16_t)CALL(Card_SpellIcon, (uint32_t)cause->id)) == 4u;

    case KIND_METAL_DETECTOR:
        if (cause == NULL) {
            return 0;
        }
        if (((uint16_t)CALL(Card_Type, (uint32_t)cause->id)) != TYPE_TRAP) {
            return 0;
        }
        return ((uint16_t)CALL(Card_SpellIcon, (uint32_t)cause->id)) == 4u;

    case KIND_NUMINOUS_HEALER:
    case KIND_ATTACK_AND_RECEIVE:
        from = effect->from;
        trigger = ((uint32_t)(from >> 6)) & 0x3fu;
        if (trigger == 0x0eu) {
            if (((effect->value >> 24) & 0x0fu) == (uint32_t)(from & 1u)) {
                return 1;
            }
        } else {
            if (trigger != 0x10u) {
                return 0;
            }
            if (FIELD(uint8_t, effect, 0x12) == (uint8_t)(from & 1u)) {
                return 1;
            }
        }
        return 0;

    case KIND_APPROPRIATE:
        from = effect->from;
        if ((uint32_t)value_low != (uint32_t)(from & 1u) && (Duel_Phase & 0x0eu) != 0) {
            return (from & 0xfc0u) == 0x6c0u;
        }
        return 0;

    case KIND_FORCED_REQUISITION:
        from = effect->from;
        if ((uint32_t)value_low == (uint32_t)(from & 1u)) {
            return (from & 0xfc0u) == 0x780u;
        }
        return 0;
    }

    return 0;
}

/* Backup Soldier: needs five monsters lying in a graveyard */
GAME_FN(0x581b30, CDECLCALL, uint32_t, CanUse_BackupSoldier, (Effect *effect)) {
    if ((int32_t)CALL(Grave_CountMonsters, effect->player) < 5) {
        return 0;
    }
    uint32_t kind = CALL(Card_Kind, effect->id);
    return CALL(Selection_Build, effect->player, kind, 0) != 0;
}

GAME_FN(0x581b80, CDECLCALL, uint32_t, CanUse_Ceasefire, (void)) {
    uint32_t s, i;
    for (s = 0; s < 2; s++) {
        uint32_t base = ADDR(Place_Flags) + (s & 1) * 0xd44;
        for (i = 0; i < 5; i++) {
            uint32_t p = base + i * 0x90;
            if ((*(uint32_t *)(p - 6) & 0xfff) != 0 &&
                (*(uint16_t *)p & 2) == 0 &&
                (*(uint16_t *)p & 1) != 0) {
                return 1;
            }
        }
    }
    for (s = 0; s < 2; s++) {
        uint32_t base = ADDR(Place_Card) + (s & 1) * 0xd44;
        for (i = 0; i < 5; i++) {
            uint32_t p = base + i * 0x90;
            if ((*(uint32_t *)p & 0xfff) != 0 &&
                (*(uint8_t *)(p + 6) & 2) != 0) {
                uint32_t v = *(uint16_t *)p & 0xfff;
                if (CALL(Card_IsEffectMonster, v) != 0)
                    return 1;
            }
        }
    }
    return 0;
}

GAME_FN(0x581c30, CDECLCALL, uint32_t, CanUse_ShallowGrave, (Effect *effect)) {
    if (!CALL(Player_CanSpecialSummon, effect->player)) return 0;
    for (uint32_t player = 0; player < 2; player++) {
        if (!CALL(Field_CountFreeZones, player)) return 0;
        uint32_t kind = CALL(Card_Kind, effect->id);
        if (!CALL(Selection_Build, player, kind, 0)) return 0;
    }
    return 1;
}

/* Premature Burial costs 800 life points on top of what Call of the Haunted needs */
GAME_FN(0x581c90, CDECLCALL, uint32_t, CanUse_PrematureBurial, (Effect *effect, uint32_t arg2, uint32_t arg3)) {
    if (PLAYER_OF(effect->player)->life <= 800) return 0;
    return CALL(CanUse_CallOfTheHaunted, effect, arg2, arg3);
}

/* Inspection: only in the other player's standby phase, if its owner has over 500 life points and the other player holds a card */
GAME_FN(0x581cd0, CDECLCALL, uint32_t, CanUse_Inspection, (Effect *effect)) {
    uint16_t from = effect->from;

    if ((from & 0x3000) != 0x1000)      /* only the lasting effect (part 1) asks this */
        return 1;

    uint8_t phase = Duel_Phase;
    if ((phase & 0xe) != 2)             /* 2 = PHASE_STANDBY in bits 1 to 3 */
        return 0;
    if (((from ^ phase) & 1) == 0)      /* the card belongs to the turn player */
        return 0;

    uint32_t player = from & 1;
    if (*(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + player * 0xd44) <= 0x1f4u)
        return 0;

    uint32_t turn_player = (0xffffffffu - player) & 1;
    if (*(uint8_t *)((uint8_t *)ADDR(Player_HandCount) + turn_player * 0xd44) == 0)
        return 0;

    return 1;
}

/* only answers the trigger of a direct attack */
GAME_FN(0x581d60, CDECLCALL, uint32_t, CanUse_SebeksBlessing, (Effect *effect)) {
    if (effect->index != 14) return 0;

    uint32_t battle = Battle_State;
    if (effect->player != (battle & 1)) return 0;
    if (!(battle & 4)) return 0;

    uint16_t value = FIELD(uint16_t, effect, 0x10);
    if (CALL(Place_CanBeTargeted, battle & 1, (battle >> 8) & 7) == 0) return 0;
    return value != 0;
}

GAME_FN(0x581de0, CDECLCALL, uint32_t, CanUse_Riryoku, (void)) {
    int32_t count = (int32_t)(CALL(Field_CountMonstersIf, 1, 1, 0) + CALL(Field_CountMonstersIf, 0, 1, 0));
    return count >= 2;
}

/* Usable while this side's life points are above 1000 and the other player has a face-down card. */
GAME_FN(0x581e10, CDECLCALL, uint32_t, CanUse_SealOfTheAncients, (Effect *effect)) {
    uint32_t player = FIELD(uint8_t, effect, 2) & 1;
    if (PLAYER_OF(player)->life > 1000) {
        for (uint32_t place = 0; place <= PLACE_FIELD; place++) {
            Place *spot = PLACE_OF(player ^ 1, place);
            if (spot->card.id != 0 && !spot->face_up) return 1;
        }
    }
    return 0;
}

GAME_FN(0x581e80, CDECLCALL, uint32_t, CanUse_GracefulDice, (Effect *effect)) {
    return (int32_t)CALL(Field_CountMonstersIf, effect->player, 1, 0) > 0;
}

GAME_FN(0x581eb0, CDECLCALL, uint32_t, CanUse_SkullDice, (const Effect *effect)) {
    uint32_t player = effect->player ^ 1;
    return (int32_t)CALL(Field_CountMonstersIf, player, 1, 0) > 0;
}

GAME_FN(0x581ee0, CDECLCALL, uint32_t, CanUse_Exchange, (Effect *effect, uint32_t unused, uint32_t value)) {
    if (PLAYER_OF(effect->player ^ 1)->hand_count == 0) return 0;
    uint32_t mine = PLAYER_OF(effect->player)->hand_count;
    return (int32_t)(mine - value) > 0;
}

GAME_FN(0x581f40, CDECLCALL, uint32_t, CanUse_ThousandKnives, (Effect *effect)) {
    uint32_t player = effect->player;

    if (CALL(Field_CountMonstersIf, 1 - player, 0, 0) == 0)
        return 0;
    if ((int32_t)CALL(Field_CountActive, player, KIND_DARK_MAGICIAN) > 0)
        return 1;
    if ((int32_t)CALL(Field_CountActive, player, KIND_SKILLED_DARK_MAGICIAN) > 0)
        return 1;
    return (int32_t)CALL(Field_CountActive, player, KIND_DARK_ERADICATOR_WARLOCK) > 0;
}

GAME_FN(0x581fc0, CDECLCALL, uint32_t, CanUse_DarkMagicCurtain, (Effect *effect)) {
    uint32_t player = effect->player;

    if (CALL(Field_CountFreeZones, player) == 0)
        return 0;
    if (CALL(Player_CanSpecialSummon, player) == 0)
        return 0;
    if ((PLAYER_OF(player)->places[PLACE_ITSELF].state & 1 << PLAYER_FLAG_SUMMONED) != 0)
        return 0;

    uint32_t kind = CALL(Card_Kind, effect->id);
    return (int32_t)CALL(Selection_Build, effect->player, kind, 0) > 0;
}

GAME_FN(0x582040, CDECLCALL, uint32_t, CanUse_MysticBox, (Effect *effect)) {
    if (CALL(Effect_CountTargetsOf, effect, 1 - effect->player) == 0)
        return 0;
    return CALL(Effect_CountTargetsOf, effect, effect->player) != 0 ? 2 : 0;
}

GAME_FN(0x582080, CDECLCALL, uint32_t, CanUse_SoulExchange, (void)) {
    return DUEL.phase.phase == PHASE_MAIN1;
}

/* the deck must still hold enough cards to draw for every card given up */
GAME_FN(0x5820a0, CDECLCALL, uint32_t, CanUse_CardDestruction, (Effect *effect, uint32_t unused, uint32_t value)) {
    uint32_t player = effect->player;
    uint32_t hand = PLAYER_OF(player)->hand_count;
    uint32_t deck = PLAYER_OF(player)->deck_count;
    return (int32_t)deck >= (int32_t)(hand - value);
}

GAME_FN(0x5820e0, CDECLCALL, uint32_t, CanUse_Chimera, (Effect *effect)) {
    if (CALL(Field_CountFreeZones, effect->player) == 0)
        return 0;
    if (CALL(Player_CanSpecialSummon, effect->player) == 0)
        return 0;

    uint32_t kind = CALL(Card_Kind, effect->id);
    return (int32_t)CALL(Selection_Build, effect->player, kind, 0) > 0;
}

/* The effect of a set card that was attacked may be used when the card lies in defense position. */
GAME_FN(0x582140, CDECLCALL, uint32_t, CanUse_WhenSetAttacked, (Effect *effect)) {
    uint16_t from = effect->from;

    if ((from & 0xfc0) != 0x4c0)
        return 0;
    if (FIELD(uint8_t, effect, 0x10) == FIELD(uint8_t, effect, 0x12))
        return 0;

    uint32_t index = (from & 1) * 0xd44 + ((from >> 1) & 0x1f) * 0x90;
    return *(uint8_t *)(ADDR(Place_Flags) + index) & 1;
}

GAME_FN(0x5821a0, CDECLCALL, uint32_t, CanUse_Scapegoat, (Effect *effect)) {
    uint32_t player = effect->player;
    if (PLAYER_OF(player)->places[PLACE_ITSELF].state & (1u << PLAYER_FLAG_SUMMONED)) return 0;
    if ((int32_t)CALL(Field_CountFreeZones, player) < 4) return 0;
    return CALL(Player_CanSpecialSummon, effect->player) != 0;
}
