/* When spells and traps can be used */
#include "../../types/battle.h"
#include "../../cards.h"

/* Toon World needs its player to have more than 1000 life points */
GAME_FN(0x580330, CDECLCALL, uint32_t, CanUse_ToonWorld, (const Effect *effect)) {
    return PLAYER_OF(effect->player)->life > 1000;
}

/* The Flute needs a free monster zone, a normal-summonable monster in hand and Lord of D. on the table */
GAME_FN(0x580360, CDECLCALL, uint32_t, CanUse_FluteOfSummoningDragon, (Effect *effect)) {
    uint32_t player = FIELD(volatile uint8_t, effect, 2) & 1;
    if (CALL(Field_CountFreeZones, player) == 0)
        return 0;

    player = FIELD(volatile uint8_t, effect, 2) & 1;
    if (CALL(Player_CanSpecialSummon, player) == 0)
        return 0;

    if ((int32_t)CALL(Field_CountActiveBoth, KIND_LORD_OF_D) <= 0)
        return 0;

    player = FIELD(volatile uint8_t, effect, 2) & 1;
    uint32_t hand_count = GAME_VAR(volatile uint8_t, ADDR(Player_HandCount) + 0xd44 * player);
    if (hand_count == 0)
        return 0;

    uint32_t index = 0;
    for (;;) {
        player = FIELD(volatile uint8_t, effect, 2) & 1;
        uint32_t kind = GAME_VAR(volatile uint16_t, ADDR(Player_Hand) + 4 * (index + 0x351 * player)) & 0xfff;
        if ((CALL(Card_Type, kind) & 0xffff) == 1 && CALL(Card_IsSpecialSummonOnly, kind) == 0)
            return 1;
        index++;
        player = FIELD(volatile uint8_t, effect, 2) & 1;
        hand_count = GAME_VAR(volatile uint8_t, ADDR(Player_HandCount) + 0xd44 * player);
        if ((int32_t)index >= (int32_t)hand_count)
            break;
    }
    return 0;
}

/* The trap must lie in a spell zone and point at a face up monster with 2000 attack or less */
GAME_FN(0x580450, CDECLCALL, uint32_t, CanUse_ChainDestruction, (Effect *effect)) {
    if (effect->index < 5 || effect->index > 7)
        return 0;

    uint32_t spot = effect->value;
    uint32_t player = spot >> 8 & 1;
    uint32_t place = spot >> 9 & 0xf;
    const Place *target = PLACE_OF(player, place);

    if (target->card.id == 0)
        return 0;
    if (!target->face_up)
        return 0;
    if (!CALL(Place_CanBeTargeted, player, place))
        return 0;
    return (int32_t)CALL(Monster_Attack, player, place) <= 2000 ? 2 : 0;
}

/* The three trap holes: a face-up monster of the other player, kept down by its stats */
GAME_FN(0x5804f0, CDECLCALL, uint32_t, CanUse_TrapHole, (Effect *effect)) {
    /* the low word of value: the monster the trap falls on */
    uint16_t target = FIELD(uint16_t, effect, 0x10);

    if (effect->index != 5 && effect->index != 6)
        return 0;

    uint32_t place = target >> 9 & 0xf;
    uint32_t player = target >> 8 & 1;
    Place *spot = PLACE_OF(player, place);

    if (spot->card.id == 0)
        return 0;
    if (!spot->face_up)
        return 0;
    if (CALL(Place_CanBeTargeted, player, place) == 0)
        return 0;
    if (player == effect->player)
        return 0;

    switch (CALL(Card_Kind, effect->id) & 0xffff) {
    case KIND_HOUSE_OF_ADHESIVE_TAPE:
        return (int32_t)CALL(Monster_Defense, player, place) <= 500;
    case KIND_EATGABOON:
        return (int32_t)CALL(Monster_Attack, player, place) <= 500;
    case KIND_TRAP_HOLE:
        return (int32_t)CALL(Monster_Attack, player, place) >= 1000;
    }
    return 0;
}

/* Polymerization can be used if the fusion deck holds a card the player's monsters can make */
GAME_FN(0x580600, CDECLCALL, uint32_t, CanUse_Polymerization, (Effect *effect)) {
    uint16_t from = effect->from;
    uint32_t player = (((uint32_t)from >> 14) & 1) ^ ((uint32_t)from & 1);

    if (CALL(Player_CanSpecialSummon, player) == 0) {
        return 0;
    }

    if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
        CALL(Hint_Set, KIND_FLAME_SWORDSMAN);
    }

    /* one word holds a player's grave count in the low byte and his fusion deck count in the high one;
     * Player_Fusion lies 0x6a2 words past Player_GraveCount, one Player apart */
    volatile uint16_t *count_word = &Player_GraveCount + player * 0x6a2;
    volatile uint16_t *entry = &Player_Fusion + player * 0x6a2;

    uint16_t counts = *count_word;
    if ((counts & 0xff00) == 0) {
        return 0;
    }

    uint32_t material[2];
    int32_t i = 0;
    for (;;) {
        uint16_t card = *entry;
        if (CALL(Fusion_CanMake, player, (uint32_t)card & 0xfff, material) != 0) {
            return 1;
        }

        counts = *count_word;
        i++;
        entry += 2;

        if (!(i < (int32_t)((uint32_t)counts >> 8))) {
            break;
        }
    }

    return 0;
}

/* Needs two targets on its own side of the table and one on the other side */
GAME_FN(0x5806c0, CDECLCALL, int32_t, CanUse_TwoProngedAttack, (Effect *effect)) {
    if ((int32_t)CALL(Effect_CountTargetsOf, effect, effect->player) < 2)
        return 0;
    return (int32_t)CALL(Effect_CountTargetsOf, effect, 1 - effect->player) >= 1 ? 2 : 0;
}

/* Monster Reborn: needs a free monster zone, a special summon, no Call of the Dark in play and a monster to pick */
GAME_FN(0x580710, CDECLCALL, uint32_t, CanUse_MonsterReborn, (Effect *effect)) {
    uint32_t player = effect->player;

    if (CALL(Field_CountFreeZones, player) == 0)
        return 0;
    if (CALL(Player_CanSpecialSummon, player) == 0)
        return 0;
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_CALL_OF_THE_DARK) > 0)
        return 0;

    uint32_t kind = CALL(Card_Kind, effect->id);
    return (int32_t)CALL(Selection_Build, player, kind, 0) > 0;
}

/* a card that draws: the deck has to hold as many cards as it draws */
GAME_FN(0x580780, CDECLCALL, uint32_t, CanUse_DrawCards, (const Effect *effect)) {
    int need;
    switch (CALL(Card_Kind, effect->id) & 0xffff) {
    case KIND_GRACEFUL_CHARITY: need = 3; break;
    case KIND_POT_OF_GREED:     need = 2; break;
    default:                    need = 1; break;
    }

    uint32_t player = effect->by_other ^ effect->player;
    return PLAYER_OF(player)->deck_count >= need;
}

/* banishing from the graveyard: Kycoo can forbid it, and Spirit Elimination asks for a monster on the table besides */
GAME_FN(0x5807f0, CDECLCALL, uint32_t, CanUse_BanishFromGrave, (Effect *effect)) {
    if (CALL(Player_CanBanishGrave, effect->player) == 0)
        return 0;

    if (CALL(Player_HasMark, effect->player, KIND_SPIRIT_ELIMINATION) != 0)
        return (int32_t)CALL(Field_CountMonsters, effect->player) > 0;

    uint32_t kind = CALL(Card_Kind, effect->id, 0);
    return (int32_t)CALL(Selection_Build, effect->player, kind, 0) > 0;
}

/* Ultimate Offering works in its owner's main phase or during the other player's battle phase */
GAME_FN(0x580870, CDECLCALL, uint32_t, CanUse_UltimateOffering,
        (Effect *effect, uint32_t unused, uint32_t flag)) {
    uint16_t from;
    uint16_t state;

    if (flag != 0)
        return 0;

    from = effect->from;
    state = GAME_VAR(uint16_t, ADDR(Duel_Phase));

    if ((from ^ state) & 1) {
        if ((state & 0xe) != 6)
            goto finish;
    } else {
        if ((state & 0xe) != 4 && (state & 0xe) != 8)
            goto finish;
    }

    uint32_t index = from & 1;
    uint32_t i = 0;
    uint32_t count = *(uint8_t *)(ADDR(Player_HandCount) + index * 0xd44);

    if (count != 0) {
        do {
            uint16_t entry = *(uint16_t *)(ADDR(Player_Hand) + (index * 0x351 + i) * 4);

            if (CALL(Summon_CheckNormal, index, entry & 0xfff) != 0)
                return 2;

            i++;
            index = FIELD(uint8_t, effect, 2) & 1;
            count = *(uint8_t *)(ADDR(Player_HandCount) + index * 0xd44);
        } while ((int32_t)i < (int32_t)count);
    }

finish:
    from = effect->from;
    return (from & 0x3000) != 0x1000;
}

/* whether the card behind effect can answer the card behind cause */
GAME_FN(0x580960, CDECLCALL, uint32_t, CanUse_AgainstEffect, (Effect *effect, Effect *cause, uint32_t mode))
{
    uint16_t cause_flags;
    uint16_t kind;
    uint32_t which;

    if (mode != 0)
        return 0;
    if (cause == NULL)
        return 0;

    cause_flags = cause->from;
    if ((uint32_t)(cause_flags & 0x3e) > 0x14)          /* the card is not in a place on the table */
        return 0;
    if ((cause_flags & 0x3000) != 0)                    /* only the card itself, not a lasting or going effect */
        return 0;

    if ((uint16_t)CALL(Card_Kind, cause->id) == KIND_SPIRITUALISM)
        return 0;

    kind = (uint16_t)CALL(Card_Kind, effect->id);

    if (kind > KIND_GRYPHON_WING) {
        if (kind > KIND_BREAKER_THE_MAGICAL_WARRIOR) {
            if (kind != KIND_RIRYOKU_FIELD)
                return 0;
            if ((uint16_t)CALL(Card_Type, cause->id) != TYPE_SPELL)
                return 0;
            return CALL(Effect_TargetsMonster, cause) != 0;
        }

        if (kind == KIND_BREAKER_THE_MAGICAL_WARRIOR) {
            /* Breaker destroys the spell of the other player while it is their turn */
            uint16_t effect_flags = effect->from;
            uint32_t effect_user = ((uint32_t)(effect_flags >> 14) & 1) ^ ((uint32_t)effect_flags & 1);
            uint16_t cause_flags;
            uint32_t cause_user;

            if ((uint32_t)(Duel_Phase & 1) != 1 - effect_user)
                return 0;

            cause_flags = cause->from;
            cause_user = ((uint32_t)(cause_flags >> 14) & 1) ^ ((uint32_t)cause_flags & 1);
            if (cause_user == effect_user)
                return 0;

            if ((uint16_t)CALL(Card_Type, cause->id) != TYPE_SPELL)
                return 0;

            effect_flags = effect->from;                /* read again, the calls may have changed it */
            return CALL(Place_CanTribute,
                        ((uint32_t)(effect_flags >> 14) & 1) ^ ((uint32_t)effect_flags & 1),
                        (uint32_t)(effect_flags & 1),
                        (uint32_t)((effect_flags >> 1) & 0x1f));
        }

        if (kind == KIND_MYSTICAL_REFPANEL) {
            uint32_t player;

            if (CALL(Card_TargetsPlayer, cause->id) == 0)
                return 0;

            kind = (uint16_t)CALL(Card_Kind, cause->id);
            if ((uint32_t)kind - KIND_THE_INEXPERIENCED_SPY > 0x3f)
                return 1;

            switch (kind) {
            case KIND_THE_INEXPERIENCED_SPY:
            case KIND_CONFISCATION:
            case KIND_DELINQUENT_DUO:
            case KIND_THE_FORCEFUL_SENTRY:
                player = effect->player;
                return PLAYER_OF(player)->hand_count != 0;
            case KIND_THE_CHEERFUL_COFFIN:
                player = effect->player ^ 1;
                return PLAYER_OF(player)->hand_count != 0;
            default:
                return 1;
            }
        }

        if (kind == KIND_MAGIC_DRAIN) {
            if ((effect->player ^ cause->player) == 0)
                return 0;
            return (uint16_t)CALL(Card_Type, cause->id) == TYPE_SPELL;
        }

        return 0;
    }

    if (kind == KIND_GRYPHON_WING) {
        if ((effect->player ^ cause->player) == 0)
            return 0;
        return (uint16_t)CALL(Card_Kind, cause->id) == KIND_HARPIES_FEATHER_DUSTER;
    }

    which = (uint32_t)kind - KIND_WHITE_HOLE;
    if (which > KIND_SEVEN_TOOLS_OF_THE_BANDIT - KIND_WHITE_HOLE)
        return 0;

    switch (which) {
    case KIND_WHITE_HOLE - KIND_WHITE_HOLE:
        if ((effect->player ^ cause->player) == 0)
            return 0;
        return (uint16_t)CALL(Card_Kind, cause->id) == KIND_DARK_HOLE;
    case KIND_CALL_OF_THE_GRAVE - KIND_WHITE_HOLE:
        if ((effect->player ^ cause->player) == 0)
            return 0;
        return (uint16_t)CALL(Card_Kind, cause->id) == KIND_MONSTER_REBORN;
    case KIND_ANTI_RAIGEKI - KIND_WHITE_HOLE:
        if ((effect->player ^ cause->player) == 0)
            return 0;
        return (uint16_t)CALL(Card_Kind, cause->id) == KIND_RAIGEKI;
    case KIND_MAGIC_JAMMER - KIND_WHITE_HOLE:
        if ((uint16_t)CALL(Card_Type, cause->id) != TYPE_SPELL)
            return 0;
        return CALL(Hand_HasEnough, (uint32_t)effect->player, 1, 0, 0, 0) != 0;
    case KIND_SEVEN_TOOLS_OF_THE_BANDIT - KIND_WHITE_HOLE:
        if ((uint16_t)CALL(Card_Type, cause->id) != TYPE_TRAP)
            return 0;
        return PLAYER_OF(effect->player)->life > 1000;
    default:
        return 0;
    }
}

/* whether there is another card in hand to discard, itself to leave that one out */
GAME_FN(0x580d20, CDECLCALL, uint32_t, CanUse_TributeToTheDoomed, (Effect *effect, uint32_t unused, uint32_t itself))
{
    return CALL(Hand_HasEnough, effect->player, 1, itself ? effect->id : 0, 0, 0) != 0;
}

GAME_FN(0x580d60, CDECLCALL, uint32_t, CanUse_SoulRelease, (Effect *effect)) {
    uint32_t player = effect->player;
    if (CALL(Player_CanBanishGrave, player) == 0)
        return 0;

    player = effect->player;
    if (CALL(Player_HasMark, player, KIND_SPIRIT_ELIMINATION) != 0) {
        player = effect->player;
        return (int32_t)CALL(Field_CountMonsters, player) > 0;
    }

    if ((Player_GraveCount & 0xff) != 0)
        return 1;
    return (Player1_GraveCount & 0xff) != 0;
}

/* Cheerful Coffin: only usable while there is a monster in the hand */
GAME_FN(0x580de0, CDECLCALL, uint32_t, CanUse_CheerfulCoffin, (uint8_t *effect)) {
    uint32_t player = effect[2] & 1;
    uint32_t hand_count = ((uint8_t *)ADDR(Player_HandCount))[player * 3396];
    if (hand_count == 0)
        return 0;
    uint32_t i = 0;
    for (;;) {
        uint16_t card = *(uint16_t *)(ADDR(Player_Hand) + 4u * (i + 849u * player));
        if ((uint16_t)CALL(Card_Type, (uint32_t)(card & 0xfff)) < 0x15)
            return 1;
        i++;
        player = effect[2] & 1;
        hand_count = ((uint8_t *)ADDR(Player_HandCount))[player * 3396];
        if ((int32_t)i >= (int32_t)hand_count)
            break;
    }
    return 0;
}

/* an opponent's monster to take and a free zone to put it in */
GAME_FN(0x580e80, CDECLCALL, uint32_t, CanUse_TakeControl, (Effect *effect)) {
    uint32_t player = effect->player;
    if (CALL(Field_CountMonsters, 1 - player) == 0)
        return 0;
    return CALL(Field_CountFreeZones, effect->player) != 0;
}

/* Solemn Judgment can stop a spell or trap being used, but not Spiritualism */
GAME_FN(0x580ec0, CDECLCALL, uint32_t, CanUse_SolemnJudgment, (Effect *effect, Effect *cause, uint32_t flag)) {
    uint32_t card = (uint32_t)effect;
    uint32_t type;

    if (flag != 0)
        return 0;

    /* triggers 0x20 to 0x22: the card being answered lies on the table, so its place is looked at */
    if (effect->index >= 0x20 && effect->index <= 0x22) {
        uint32_t spot = (uint16_t)effect->value;
        uint32_t player = spot >> 8 & 1;
        uint32_t place = spot >> 9 & 0xf;

        card = player;
        if (PLACE_OF(player, place)->card.id != 0)
            return 1;
    }

    if (!cause)
        return 0;

    /* only the low 16 bits are replaced; the upper half comes from earlier, and differs by incoming path */
    type = CALL(Card_Type, (card & 0xffff0000u) | cause->id);
    if ((uint16_t)type < TYPE_TRAP)
        return 0;
    if (cause->place > PLACE_FIELD)
        return 0;
    if (cause->part != 0)
        return 0;

    return (uint16_t)CALL(Card_Kind, (type & 0xffff0000u) | cause->id) != KIND_SPIRITUALISM;
}

/* Negates a tribute summon, counting the tributes without the card being summoned */
GAME_FN(0x580f70, CDECLCALL, int32_t, CanUse_HornOfHeaven, (Effect *effect, uint32_t cause, uint32_t answered)) {
    (void)cause;
    if (answered != 0)
        return 0;
    if (effect->index < 0x20 || effect->index > 0x22)
        return 0;
    uint16_t spot = (uint16_t)effect->value;
    uint32_t player = spot >> 8 & 1;
    uint32_t place = spot >> 9 & 0xf;
    if (place > PLACE_FIELD)
        return 0;
    if (PLACE_OF(player, place)->card.id == 0)
        return 0;
    return CALL(Field_CountTributes, effect->player, TABLE_SPOT(player, place)) != 0;
}

GAME_FN(0x581000, CDECLCALL, uint32_t, CanUse_IfOpponentHasHand, (const Effect *effect)) {
    uint32_t player = effect->player;
    return PLAYERS[player ^ 1].hand_count != 0;
}

GAME_FN(0x581040, CDECLCALL, uint32_t, CanUse_Always, (void)) {
    return 1;
}

/* Last Will: only on its own in the main phase of the player it belongs to, after one of his monsters went to the graveyard */
GAME_FN(0x581050, CDECLCALL, uint32_t, CanUse_LastWill, (Effect *effect, Effect *cause)) {
    uint16_t from = effect->from;

    if ((from & 0x3000) != 0x2000)
        return 1;
    if (cause)
        return 0;
    if ((from ^ Duel_Phase) & 1)
        return 0;
    if (DUEL.flags & 1u << DUEL_FLAG_IN_DAMAGE)
        return 0;
    if (CALL(Player_CanSpecialSummon, from & 1) == 0)
        return 0;

    uint32_t player = FIELD(uint8_t, effect, 2) & 1;
    if (CALL(Field_CountFreeZones, player) == 0)
        return 0;

    player = FIELD(uint8_t, effect, 2) & 1;
    if ((GAME_VAR(uint32_t, ADDR(Player_State) + player * 0xd44) & 0x01000000) == 0)
        return 0;

    uint32_t card_id = CALL(Card_Kind, effect->id);
    player = FIELD(uint8_t, effect, 2) & 1;
    if (CALL(Player_HasMark, player, card_id) == 0)
        return 0;

    card_id = CALL(Card_Kind, effect->id);
    player = FIELD(uint8_t, effect, 2) & 1;
    if (CALL(Selection_Build, player, card_id, 0) == 0)
        return 0;

    return 1;
}

GAME_FN(0x581130, CDECLCALL, uint32_t, CanUse_MagicalHats, (uint8_t *card, uint32_t a, uint32_t b))
{
    uint8_t turn = Duel_Phase;
    if (b || !((card[2] ^ turn) & 1) || (turn & 0xe) != 6) return 0;
    if ((int32_t)CALL(Field_CountFreeZones, card[2] & 1) < 2) return 0;
    if ((int32_t)CALL(Selection_Build, card[2] & 1, 0x3b1, 0) < 2) return 0;
    return CALL(Player_CanSpecialSummon, card[2] & 1) != 0;
}

/* Usable by the defending player while the attacking monster can be targeted. */
GAME_FN(0x5811b0, CDECLCALL, uint32_t, CanUse_WhenAttacked, (Effect *effect)) {
    if ((effect->from & 0xfc0) != 0x480)
        return 0;
    uint32_t attacker = BATTLE.attacker;
    if (attacker == effect->player)
        return 0;
    return CALL(Place_CanBeTargeted, attacker, BATTLE.attacker_place) != 0;
}

/* also judges Widespread Ruin and Magic Arm Shield, which both need a monster on the other side */
GAME_FN(0x581210, CDECLCALL, uint32_t, CanUse_MirrorForce, (Effect *effect, Effect *cause, uint32_t when)) {
    if (when != 0)
        return 0;
    if (effect->index != 0x12)
        return 0;
    if ((uint8_t)effect->value == effect->player)
        return 0;

    switch ((uint16_t)CALL(Card_Kind, effect->id)) {
    case KIND_WIDESPREAD_RUIN: {
        Place *place = &PLAYERS[effect->player ^ 1].places[PLACE_MONSTER];
        for (int i = 0; i < 5; ++i, ++place) {
            if (place->card.id != 0 && place->face_up && !place->defense)
                return 1;
        }
        return 0;
    }
    case KIND_MAGIC_ARM_SHIELD:
        if (CALL(Field_CountMonsters, effect->player) == 0)
            return 0;
        return CALL(Field_CountFreeZones, effect->player) != 0;
    case KIND_MIRROR_FORCE: {
        Place *place = &PLAYERS[effect->player ^ 1].places[PLACE_MONSTER];
        for (int i = 0; i < 5; ++i, ++place) {
            if (place->card.id != 0 && !place->defense)
                return 1;
        }
        return 0;
    }
    }
    return 0;
}

/* both players need a monster to tribute */
GAME_FN(0x581330, CDECLCALL, uint32_t, CanUse_ShareThePain, (Effect *effect)) {
    if (CALL(Field_CountTributes, effect->player, 0xffffffff) == 0)
        return 0;
    return CALL(Field_CountTributes, effect->player ^ 1, 0xffffffff) != 0;
}

/* in the standby phase, while either player has a monster on the field */
GAME_FN(0x581370, CDECLCALL, uint32_t, CanUse_CurseOfFiend, (Effect *effect, Effect *cause, uint32_t when)) {
    if (when != 0)
        return 0;
    if (DUEL.phase.phase != PHASE_STANDBY)
        return 0;
    if ((int32_t)CALL(Field_CountMonsters, effect->player) > 0)
        return 1;
    return (int32_t)CALL(Field_CountMonsters, effect->player ^ 1) > 0;
}

/* five cards besides itself to discard, and any card on the table to destroy */
GAME_FN(0x5813d0, CDECLCALL, uint32_t, CanUse_FinalDestiny, (Effect *effect, uint32_t cause, int32_t has_target)) {
    uint32_t target = (has_target == 0) ? 0 : effect->id;
    uint32_t side = FIELD(uint8_t, effect, 2) & 1;      /* the low byte of effect->from, whose lowest bit is the player */

    if (CALL(Hand_HasEnough, side, 5, target, 0, 0) == 0)
        return 0;

    for (int player = 0; player < 2; player++) {
        uint32_t *card = &Place_Card + (player & 1) * 0x351;    /* 0x351 dwords = 0xd44 bytes, one player's table */
        for (int place = 0; place <= 4; place++) {
            if ((*card & 0xfff) != 0 && CALL(Monster_IgnoresSpells, player, place) == 0)
                return 1;
            card += 0x24;                               /* 0x24 dwords = 0x90 bytes, one place */
        }
        for (int place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            if ((*card & 0xfff) != 0)
                return 1;
            card += 0x24;
        }
    }
    return 0;
}

/* Light of Intervention stops it, and two cards have to be discarded */
GAME_FN(0x581480, CDECLCALL, uint32_t, CanUse_DarknessApproaches, (Effect *effect, uint32_t cause, uint32_t has_target)) {
    if (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) != 0)
        return 0;

    uint32_t target = has_target != 0 ? effect->id : 0;
    return CALL(Hand_HasEnough, effect->player, 2, target, 0, 0) != 0;
}

/* costs life points, and the other player has to hold a card */
GAME_FN(0x5814d0, CDECLCALL, uint32_t, CanUse_PayAgainstHand, (Effect *effect)) {
    uint32_t player = effect->player;
    uint32_t cost = CALL(Card_LifeCost, player, effect->id);
    if ((int32_t)PLAYER_OF(player)->life <= (int32_t)cost)
        return 0;
    return PLAYER_OF(~player & 1)->hand_count != 0;
}

GAME_FN(0x581540, CDECLCALL, uint32_t, CanUse_FairysHandMirror, (uint8_t *card, uint8_t *other, uint32_t c)) {
    if (c || !other) return 0;
    if ((EFFECT_AT(other) & 0x3e) < 10 || (EFFECT_AT(other) & 0x3000) == 0x2000) return 0;
    if (!CALL(Effect_TargetsMonster, other)) return 0;
    if ((EFFECT_AT(other) >> 14 & 1 ^ OWNER(other)) != 1 - OWNER(card)) return 0;
    if (TYPE(EFFECT_ID(other)) != TYPE_SPELL) return 0;
    for (uint32_t player = 0; player < 2; player++) {
        for (uint32_t i = 0; i < 5; i++) {
            if (CALL(Place_CanBeTargeted, player, i) && CALL(Effect_CanRetarget, other, player, i)) return 1;
        }
    }
    return 0;
}

GAME_FN(0x581600, CDECLCALL, uint32_t, CanUse_PainfulChoice, (Effect *effect)) {
    uint32_t kind = CALL(Card_Kind, effect->id);
    return (int32_t)CALL(Selection_Build, effect->player, kind, 0) >= 5;
}

GAME_FN(0x581630, CDECLCALL, uint32_t, CanUse_Graverobber, (uint8_t *obj)) {
    uint8_t *table8 = (uint8_t *)&GAME_VAR(uint8_t, ADDR(Player_GraveCount));
    uint8_t *table16 = (uint8_t *)&GAME_VAR(uint16_t, ADDR(Player_Grave));

    uint32_t c = obj[2] & 1u;
    uint32_t block = (-1u - c) & 1u;
    uint8_t count = table8[block * 0xD44u];

    if (count == 0)
        return 0;

    uint32_t i = 0;
    for (;;) {
        uint32_t val = (uint32_t)(*(uint16_t *)(table16 + block * 0xD44u + i * 4u)) & 0xFFFu;
        uint32_t result = CALL(Card_Type, val);

        if ((uint16_t)result == 0x16u)
            return 1;

        c = obj[2] & 1u;
        i++;

        block = (-1u - c) & 1u;
        if ((int32_t)i >= (int32_t)table8[block * 0xD44u])
            break;
    }

    return 0;
}

GAME_FN(0x5816e0, CDECLCALL, uint32_t, CanUse_CallOfTheHaunted, (Effect *effect)) {
    if (CALL(Player_CanSpecialSummon, effect->player) == 0)
        return 0;
    if (CALL(Field_CountFreeZones, effect->player) == 0)
        return 0;
    uint32_t kind = CALL(Card_Kind, effect->id, 0);
    return (int32_t)CALL(Selection_Build, effect->player, kind, 0) > 0 ? 1u : 0u;
}

GAME_FN(0x581740, CDECLCALL, uint32_t, CanUse_Earthshaker, (void)) {
    uint32_t count = CALL(Field_CountMonstersIf, 1u, 1, 0) + CALL(Field_CountMonstersIf, 0u, 1, 0);
    return count != 0;
}

GAME_FN(0x581770, CDECLCALL, uint32_t, CanUse_SummonFromDeck, (Effect *effect)) {
    return CALL(Player_CanSpecialSummon, effect->player) != 0;
}
