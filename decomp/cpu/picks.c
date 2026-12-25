/* Tributes, discards and other cards the computer picks */
#include "../cards.h"
#include "../types/cursor.h"

/* whether the computer holds this card back instead of playing it */
GAME_FN(0x5ae3e0, CDECLCALL, uint32_t, Cpu_ShouldKeep, (uint32_t player, int32_t advantage, uint32_t card)) {
    uint32_t id = card & 0xffff;

    /* the five pieces of Exodia are never played */
    if (id >= KIND_RIGHT_LEG_OF_THE_FORBIDDEN_ONE && id <= KIND_EXODIA_THE_FORBIDDEN_ONE) return 1;

    if (advantage > 0) {
        if (id > KIND_MONSTER_REBORN) {
            switch (id) {
            case KIND_POT_OF_GREED: case KIND_CHANGE_OF_HEART: case KIND_MAGIC_JAMMER:
            case KIND_SEVEN_TOOLS_OF_THE_BANDIT: case KIND_MIRROR_FORCE: case KIND_HEAVY_STORM:
            case KIND_SNATCH_STEAL:
                return 1;
            case KIND_CYBER_JAR:
                if ((int32_t)CALL(Cpu_CompareFields, player) > 0) return 1;
                break;
            default:
                break;
            }
        } else if (id == KIND_MONSTER_REBORN) {
            return 1;
        } else if (id > KIND_WITCH_OF_THE_BLACK_FOREST) {
            if (id == KIND_HARPIES_FEATHER_DUSTER || id == KIND_RELINQUISHED || id == KIND_TOON_WORLD) return 1;
        } else if (id == KIND_WITCH_OF_THE_BLACK_FOREST) {
            if (advantage == 1) return 1;
        } else if (id > KIND_RAIGEKI) {
            if (id == KIND_SWORDS_OF_REVEALING_LIGHT) return 1;
        } else if (id >= KIND_DARK_HOLE) {
            return 1;
        } else if (id == KIND_SANGAN) {
            if (advantage == 1) return 1;
        }
    }

    if (advantage < 2) return 0;

    if (id < KIND_THE_CLAW_OF_HERMOS) {
        if (id == KIND_MAGICIAN_OF_FAITH) return CALL(Grave_CountType, player, TYPE_SPELL) == 0;
        if (id > KIND_TRAP_MASTER) {
            switch (id) {
            case KIND_BOWGANIAN:
                return CALL(Field_CountSetReady, 1 - player, 0) == 0;
            case KIND_GEAR_GOLEM_THE_MOVING_FORTRESS: case KIND_WATTGIRAFFE:
            case KIND_SONIC_SHOOTER: case KIND_JINZO_RETURNER:
                return CALL(Field_CountActiveBoth, KIND_GRAVITY_BIND) == 0;
            default:
                return 0;
            }
        }
        if (id == KIND_TRAP_MASTER) return CALL(Field_CountSetReady, 1 - player, 0) == 0;
        switch (id) {
        case KIND_TIME_WIZARD:
            return (int32_t)CALL(Cpu_CompareFields, player) > 0;
        case KIND_DRAGON_PIPER: {
            uint32_t foe = 1 - player;
            if (CALL(Field_CountActive, foe, KIND_DRAGON_CAPTURE_JAR) != 0) return 0;
            int32_t in_hand = (int32_t)CALL(Hand_CountKind, foe, KIND_DRAGON_CAPTURE_JAR);
            int32_t in_grave = (int32_t)CALL(Grave_CountKind, foe, KIND_DRAGON_CAPTURE_JAR);
            return in_hand + in_grave > 0;
        }
        case KIND_KURIBOH:
            return 1;
        case KIND_MASK_OF_DARKNESS:
            return CALL(Grave_CountType, player, TYPE_TRAP) == 0;
        default:
            return 0;
        }
    } else {
        if (id > KIND_COPYCAT) {
            if (id != KIND_THE_LEGENDARY_FISHERMAN && id != KIND_DIVINE_DRAGON_AQUABIZARRE) {
                if (id == KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE) return 1;
                return 0;
            }
            if (CALL(Terrain_Is, KIND_UMI) != 0) return 0;
            int32_t in_hand = (int32_t)CALL(Hand_CountKind, player, KIND_UMI);
            int32_t in_grave = (int32_t)CALL(Grave_CountKind, player, KIND_UMI);
            if (in_hand + in_grave < 1) return 0;
            return 1;
        }
        if (id == KIND_COPYCAT) return CALL(Field_CountMonstersIf, 1 - player, 1, 0) == 0;
        switch (id) {
        case KIND_SUBMARINEROID: case KIND_GOBLIN_BLACK_OPS:
            return CALL(Field_CountActiveBoth, KIND_GRAVITY_BIND) == 0;
        case KIND_WEATHER_REPORT: {
            uint32_t foe = 1 - player;
            if (CALL(Field_CountActive, foe, KIND_SWORDS_OF_REVEALING_LIGHT) != 0) return 0;
            int32_t in_hand = (int32_t)CALL(Hand_CountKind, foe, KIND_SWORDS_OF_REVEALING_LIGHT);
            int32_t in_grave = (int32_t)CALL(Grave_CountKind, foe, KIND_SWORDS_OF_REVEALING_LIGHT);
            return in_hand + in_grave > 0;
        }
        case KIND_TIGER_DRAGON:
            return CALL(Field_CountSetReady, 1 - player, 0) == 0;
        default:
            return 0;
        }
    }
}

/* cards that do something when they go to the graveyard */
GAME_FN(0x5ae8f0, CDECLCALL, uint32_t, Cpu_IsWorthLosing, (uint32_t card)) {
    switch (KIND(card)) {
    case KIND_SANGAN: case 0x12f: case 0x136: case 0x138: case 0x139: case 0x140: case 0x1cd:
    case 0x1de: case KIND_WITCH_OF_THE_BLACK_FOREST: case 0x412: case 0x414: case 0x454: case 0x456:
    case 0x45a ... 0x45d: case 0x45f: case 0x460: case 0x463: case 0x4da: case 0x4e9: case 0x57d:
        return 1;
    }
    return 0;
}

/* the other player's monsters and ones it wants to lose */
GAME_FN(0x5ae9c0, CDECLCALL, uint32_t, Cpu_PickCheapTribute, (uint32_t player, uint32_t skip, uint32_t for_summon)) {
    uint32_t me = player;
    uint32_t place;
    uint32_t stats[3];
    uint32_t base, p;

    for (place = 0; (int32_t)place < 5; place++) {
        if (CALL(Cpu_CanTribute, me, 1 - me, place, for_summon) != 0) {
            uint32_t spot = ((place & 0xff) << 8) | ((1 - me) & 0xff);
            if (skip != spot) {
                return spot;
            }
        }
    }

    base = ADDR(Place_Card) + (me & 1) * 0x351 * 4;

    p = base;
    for (place = 0; (int32_t)place < 5; place++, p += 0x90) {
        if ((FIELD(uint16_t, p, 0) & 0xfff) != 0 &&
            skip != (((place & 0xff) << 8) | (me & 0xff)) &&
            CALL(Place_HasMark, me, place, KIND_CHANGE_OF_HEART) != 0 &&
            CALL(Cpu_CanTribute, me, me, place, for_summon) != 0) {
            return ((place & 0xff) << 8) | (me & 0xff);
        }
    }

    p = base;
    for (place = 0; (int32_t)place < 5; place++, p += 0x90) {
        uint32_t id = FIELD(uint16_t, p, 0) & 0xfff;
        if (id != 0 &&
            skip != (((place & 0xff) << 8) | (me & 0xff)) &&
            ((FIELD(uint32_t, p, 0) >> 12) & 1) == me) {
            uint32_t kind = CALL(Card_Kind, id) & 0xffff;
            if ((kind == KIND_SANGAN || kind == KIND_WITCH_OF_THE_BLACK_FOREST) &&
                CALL(Cpu_CanTribute, me, me, place, for_summon) != 0) {
                return ((place & 0xff) << 8) | (me & 0xff);
            }
        }
    }

    p = base;
    for (place = 0; (int32_t)place < 5; place++, p += 0x90) {
        if ((FIELD(uint16_t, p, 0) & 0xfff) != 0 &&
            skip != (((place & 0xff) << 8) | (me & 0xff))) {
            if (CALL(Place_CountAttached, me, place, KIND_EKIBYO_DRAKMORD) != 0 ||
                CALL(Place_CountAttached, me, place, KIND_BLAST_SPHERE) != 0 ||
                CALL(Place_CountAttached, me, place, KIND_NIGHTMARE_WHEEL) != 0 ||
                CALL(Place_CountAttached, me, place, KIND_SHADOW_SPELL) != 0 ||
                CALL(Place_CountAttached, me, place, KIND_SPELLBINDING_CIRCLE) != 0) {
                return ((place & 0xff) << 8) | (me & 0xff);
            }
        }
    }

    if (for_summon != 0) {
        return 0xffffffff;
    }

    /* from here for_summon holds the strongest monster it will still pay for, player the pick */
    for_summon = 0x514;
    player = 0xffffffff;
    p = base;
    for (place = 0; (int32_t)place < 5; place++, p += 0x90) {
        uint32_t id = FIELD(uint16_t, p, 0) & 0xfff;
        if (id != 0) {
            uint32_t spot = (((place & 0xff) << 8) & 0xffff) | (me & 0xff);
            if (spot != skip &&
                CALL(Cpu_CanTribute, me, me, place, 0) != 0 &&
                (uint16_t)CALL(Card_Frame, id) == 0) {
                int32_t attack, defense, better;
                CALL(Monster_CalcStats, me, place, stats);
                attack = (int32_t)stats[1];
                defense = (int32_t)stats[2];
                better = (attack > defense) ? attack : defense;
                if ((uint32_t)better <= for_summon) {
                    player = spot;
                    for_summon = (uint32_t)better;
                }
            }
        }
    }
    return player;
}

GAME_FN(0x5aecb0, CDECLCALL, uint32_t, Cpu_CanTribute, (uint32_t player, uint32_t side, uint32_t place, int32_t for_summon)) {
    if (for_summon != 0) {
        return CALL(Place_CanTributeForSummon, player, side, place);
    }
    return CALL(Place_CanTribute, player, side, place);
}

/* only one weaker than the card it's for */
GAME_FN(0x5aece0, CDECLCALL, uint32_t, Cpu_PickTributeFor, (uint32_t player, uint32_t skip, uint32_t kind, int32_t for_summon)) {
    uint32_t pick_for_summon = (for_summon == 0) ? 1u : 0u;
    uint32_t spot = CALL(Cpu_PickCheapTribute, player, skip, pick_for_summon);
    if (spot != 0xffffffff) {
        return spot;
    }

    spot = CALL(Cpu_PickTribute, player, skip, pick_for_summon);
    if (spot != 0xffffffff) {
        uint32_t victim_player = spot & 0xff;
        uint32_t victim_place = (spot >> 8) & 0xff;
        int32_t victim_attack = (int32_t)CALL(Monster_Attack, victim_player, victim_place);
        int32_t needed = (int32_t)(CALL(Card_Attack, kind) & 0xffff);
        if (needed > victim_attack) {
            return spot;
        }
    }
    return 0xffffffff;
}

/* picks a monster to offer as tribute: Cpu_PickCheapTribute first, otherwise the cheapest monster
 * that can be tributed, never the one at skip_spot */
GAME_FN(0x5aed60, CDECLCALL, uint32_t, Cpu_PickTribute, (uint32_t player, uint32_t skip_spot, uint32_t mode))
{
    uint32_t best = 0xffffffffu;
    uint32_t pick = CALL(Cpu_PickCheapTribute, player, skip_spot, mode);
    if (pick == 0xffffffffu) {
        for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
            uint32_t id = PLACE_OF(player, place)->card.id;
            uint32_t spot = (place << 8) | (player & 0xff);
            if (id != 0 && spot != skip_spot && CALL(Cpu_CanTribute, player, player, place, mode) != 0) {
                uint32_t stats[3];
                CALL(Monster_CalcStats, player, place, stats);
                uint32_t cost = stats[2] + stats[1] * 2;
                uint16_t kind = (uint16_t)CALL(Card_Kind, id);
                if (kind == KIND_RELINQUISHED || kind == KIND_THOUSAND_EYES_RESTRICT) cost = 0xfffffffeu;
                if (cost < best) {
                    best = cost;
                    pick = spot;
                }
            }
        }
    }
    return pick;
}

/* whether the player can pay the tributes the card of this kind needs */
GAME_FN(0x5aee70, CDECLCALL, uint32_t, Cpu_HasTributesFor, (uint32_t player, uint32_t kind, int32_t allow_any))
{
    uint32_t level = CALL(Card_Level, kind) & 0xffff;
    int32_t tributes;
    int32_t spot;
    int32_t paid;
    if (level > 6) {
        tributes = 2;
    } else if (level <= 4) {
        tributes = 0;
    } else {
        tributes = 1;
    }
    spot = -1;
    paid = 0;
    if (tributes > 0) {
        do {
            spot = (int32_t)CALL(Cpu_PickTributeFor, player, (uint32_t)spot, kind & 0xffff, (uint32_t)(allow_any == 0));
            if (spot == -1) {
                return 0;
            }
            paid++;
        } while (paid < tributes);
    }
    return 1;
}

/* 2 on the field, 1 nowhere, 0 may still come */
GAME_FN(0x5aef10, CDECLCALL, uint32_t, Cpu_CheckRapidFireMagician, (uint32_t player))
{
    if (CALL(Field_CountActive, player, KIND_RAPID_FIRE_MAGICIAN) != 0) return 2;
    int32_t in_hand = CALL(Hand_CountKind, player, KIND_RAPID_FIRE_MAGICIAN);
    int32_t in_grave = CALL(Grave_CountKind, player, KIND_RAPID_FIRE_MAGICIAN);
    return in_hand + in_grave <= 0;
}

/* attack plus defense: the smaller, the weaker the card */
static int32_t Hand_CardCost(uint32_t id)
{
    uint32_t defense = (uint16_t)CALL(Card_Defense, id);
    uint32_t attack = CALL(Card_Attack, id) & 0xffff;
    return (int32_t)(defense + attack);
}

/* Finds the weakest monster in a hand to give away, passing over cards the computer would rather
 * keep. The real hand is searched first, then the one in `players`, each round with weaker
 * conditions. Returns its place in the hand, -1 when nothing fits. */
GAME_FN(0x5aef60, CDECLCALL, uint32_t, Cpu_PickWeakestInHand, (Player *players, uint32_t player)) {
    Player *copy = &players[player & 1];
    int32_t best = -1;
    int32_t best_cost = 9999;

    /* the real hand, plain monsters only */
    for (uint32_t i = 0; i < PLAYER_OF(player)->hand_count; i++) {
        uint32_t id = PLAYER_OF(player)->hand[i].id;
        if (id != 0 && (uint16_t)CALL(Card_Type, id) < TYPE_TRAP && (uint16_t)CALL(Card_Frame, id) == 0) {
            uint32_t kind = CALL(Card_Kind, id);
            if (CALL(Cpu_ShouldKeep, player, 1, kind, id) == 0) {
                int32_t cost = Hand_CardCost(id);
                if (cost < best_cost) {
                    best_cost = cost;
                    best = i;
                }
            }
        }
    }
    if (best >= 0)
        return best;

    /* the hand in `players`, monsters of any kind */
    best_cost = 9999;
    for (uint32_t i = 0; i < PLAYER_OF(player)->hand_count; i++) {
        uint32_t id = copy->hand[i].id;
        if (id != 0 && (uint16_t)CALL(Card_Type, id) < TYPE_TRAP) {
            uint32_t kind = CALL(Card_Kind, id);
            if (CALL(Cpu_ShouldKeep, player, 1, kind, id) == 0) {
                int32_t cost = Hand_CardCost(id);
                if (cost < best_cost) {
                    best_cost = cost;
                    best = i;
                }
            }
        }
    }
    if (best >= 0)
        return best;

    /* still nothing: any card at all */
    best_cost = 9999;
    for (uint32_t i = 0; i < PLAYER_OF(player)->hand_count; i++) {
        uint32_t id = copy->hand[i].id;
        uint32_t kind = CALL(Card_Kind, id);
        if (CALL(Cpu_ShouldKeep, player, 1, kind, id) == 0) {
            int32_t cost = Hand_CardCost(id);
            if (cost < best_cost) {
                best_cost = cost;
                best = i;
            }
        }
    }
    return best;
}

/* the hand monster with the strongest attack to summon, level 5 or more if there is one */
GAME_FN(0x5af1d0, CDECLCALL, uint32_t, Cpu_PickStrongestInHand, (Player *players, uint32_t player)) {
    uint32_t best_score = 0xffffffffu;
    uint32_t best_index = 0xffffffffu;
    Player *p = &players[player & 1];

    if (PLAYER_OF(player)->hand_count != 0) {
        for (uint32_t i = 0; (int32_t)i < (int32_t)PLAYER_OF(player)->hand_count; i++) {
            uint32_t card = p->hand[i].id;
            if (card == 0 || (uint16_t)CALL(Card_Type, card) >= TYPE_TRAP)
                continue;
            if (CALL(Card_IsSpecialSummonOnly, card) != 0)
                continue;
            uint32_t kind = CALL(Card_Kind, card);
            if (CALL(Cpu_ShouldKeep, player, 1, kind) != 0)
                continue;
            uint32_t attack = (uint32_t)(uint16_t)CALL(Card_Attack, card);
            if ((int32_t)attack <= (int32_t)best_score)
                continue;
            if ((uint16_t)CALL(Card_Level, card) > 4u) {
                best_score = attack;
                best_index = i;
            }
        }
        if ((int32_t)best_index >= 0)
            return best_index;
    }

    if (PLAYER_OF(player)->hand_count != 0) {
        for (uint32_t i = 0; (int32_t)i < (int32_t)PLAYER_OF(player)->hand_count; i++) {
            uint32_t card = p->hand[i].id;
            if (card == 0 || (uint16_t)CALL(Card_Type, card) >= TYPE_TRAP)
                continue;
            if (CALL(Card_IsSpecialSummonOnly, card) != 0)
                continue;
            uint32_t kind = CALL(Card_Kind, card);
            if (CALL(Cpu_ShouldKeep, player, 1, kind) != 0)
                continue;
            uint32_t attack = (uint32_t)(uint16_t)CALL(Card_Attack, card);
            if ((int32_t)attack <= (int32_t)best_score)
                continue;
            best_score = attack;
            best_index = i;
        }
    }
    return best_index;
}

/* which hand card to pay with or throw away */
GAME_FN(0x5af370, CDECLCALL, uint32_t, Cpu_PickDiscard, (uint32_t player)) {
    if ((int32_t)CALL(Hand_FindKind, player, KIND_MONSTER_REBORN) >= 0 ||
        (int32_t)CALL(Hand_FindKind, player, KIND_PREMATURE_BURIAL) >= 0 ||
        CALL(Cpu_HasUsable, player, KIND_CALL_OF_THE_HAUNTED) != 0) {
        if ((int32_t)CALL(Field_CountFreeZones, player) > 0) {
            uint32_t pick = CALL(Cpu_PickStrongestInHand, ADDR(Player_LifePoints), player);
            if ((int32_t)pick >= 0)
                return pick;
        }
    }

    uint32_t base = (player & 1) * 0xd44u;
    uint8_t *hand_count = (uint8_t *)ADDR(Player_HandCount) + base;
    uint16_t *hand = (uint16_t *)ADDR(Player_Hand) + (base >> 1);
    uint8_t count = *hand_count;
    if (count != 0) {
        uint32_t i = 0;
        for (;;) {
            uint32_t word = hand[i * 2] & 0xfff;
            if ((uint16_t)CALL(Card_Kind, word) == KIND_SINISTER_SERPENT)
                return i;
            count = *hand_count;
            i++;
            if ((int32_t)i >= (int32_t)(uint32_t)count)
                break;
        }
    }
    return CALL(Cpu_PickWeakestInHand, ADDR(Player_LifePoints), player);
}

/* a discard that fits what is asked: monsters only, spells only, or no spells */
GAME_FN(0x5af450, CDECLCALL, int32_t, Cpu_PickDiscardOf,
        (uint32_t side, int32_t monsters_only, int32_t no_spells, int32_t spells_only)) {
    if (CALL(Hand_HasEnough, side, 1, 0, monsters_only, spells_only) == 0)
        return -1;

    Player *p = PLAYER_OF(side);
    int32_t slot = (int32_t)CALL(Cpu_PickDiscard, side);
    if (slot < 0)
        slot = (int32_t)CALL(Rand_Range, p->hand_count);

    for (;;) {
        Card *card = &p->hand[slot];
        uint32_t id = card->id;
        uint32_t ok = 1;

        if (monsters_only != 0 && CALL(Card_IsMonster, id) == 0)
            ok = 0;
        if (spells_only != 0 && (uint16_t)CALL(Card_Type, id) != TYPE_SPELL)
            ok = 0;
        if (no_spells != 0 && (uint16_t)CALL(Card_Type, id) == TYPE_SPELL)
            ok = 0;

        if (CALL(Hand_IsParasite, side, &card->word) == 0 && ok != 0)
            break;
        slot = (int32_t)CALL(Rand_Range, p->hand_count);
    }
    return slot;
}

GAME_FN(0x5af5a0, CDECLCALL, int32_t, Cpu_PickCard, (uint32_t param1, uint32_t param2, uint32_t param3)) {
    uint32_t masked = param3 & 0xffff;
    uint32_t cardId = CALL(Card_Kind, param2);
    uint32_t valid = CALL(Selection_Build, param1, cardId, masked);
    if (valid == 0) {
        return -1;
    }
    int32_t handle = (int32_t)CALL(Cpu_ChooseFromSelection, param1, param2, param3);
    if (handle < 0) {
        return -1;
    }
    CALL(Selection_Pick, (uint32_t)handle);
    return handle;
}

/* the higher of a card's attack and defense */
static uint32_t best_stat(uint32_t card)
{
    uint32_t defense = CALL(Card_Defense, card) & 0xffff;
    uint32_t attack = CALL(Card_Attack, card) & 0xffff;
    if ((uint16_t)attack > (uint16_t)defense) return CALL(Card_Attack, card) & 0xffff;
    return CALL(Card_Defense, card) & 0xffff;
}

/* the same, asked the other way round */
static uint32_t best_stat_to_take(uint32_t card)
{
    uint32_t defense = CALL(Card_Defense, card) & 0xffff;
    uint32_t attack = CALL(Card_Attack, card) & 0xffff;
    if ((uint16_t)attack <= (uint16_t)defense) return CALL(Card_Defense, card) & 0xffff;
    return CALL(Card_Attack, card) & 0xffff;
}

/* which card the computer takes when it's offered a list to pick from */
GAME_FN(0x5af600, CDECLCALL, uint32_t, Cpu_ChooseFromSelection, (uint32_t player, uint32_t card)) {
    uint32_t count = GAME_VAR(uint32_t, ADDR(Selection_Count)) & 0xffff;
    const Card *cards = SELECTION.cards;
    uint32_t found, kind, i;
    if (count == 0) return 0xffffffff;

    /* while Exodia's head is in play, take what gets the other pieces */
    if (CALL(Player_HasKindAnywhere, player, KIND_EXODIA_THE_FORBIDDEN_ONE) != 0) {
        kind = CALL(Card_Kind, card) & 0xffff;
        if (kind > KIND_CALL_OF_THE_HAUNTED) {
            if (kind - KIND_SPEAR_CRETIN <= KIND_PREMATURE_BURIAL - KIND_SPEAR_CRETIN) {
                if (kind == KIND_SPEAR_CRETIN || kind == KIND_THE_SHALLOW_GRAVE || kind == KIND_PREMATURE_BURIAL) goto bring_back;
                if (kind == KIND_MYSTIC_TOMATO) goto bring_back_or_other;
                if (kind == KIND_BACKUP_SOLDIER) goto get_exodia_piece;
            }
            goto by_card;
        }
        if (kind == KIND_CALL_OF_THE_HAUNTED) goto bring_back;
        if (kind > KIND_MONSTER_REBORN) {
            if (kind == KIND_LAST_WILL) goto bring_back_or_other;
            if (kind == KIND_PAINFUL_CHOICE) goto offer_pieces;
            goto by_card;
        }
        if (kind == KIND_MONSTER_REBORN) goto bring_back;
        if (kind == KIND_SANGAN || kind == KIND_WITCH_OF_THE_BLACK_FOREST) goto get_exodia_piece;
        goto by_card;
    }
    goto by_card;

bring_back:
    found = CALL(Selection_FindKindOf, player, KIND_SANGAN);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKindOf, player, KIND_WITCH_OF_THE_BLACK_FOREST);
    if ((int32_t)found >= 0) return found;
    goto by_card;

get_exodia_piece:
    found = CALL(Selection_FindKind, KIND_RIGHT_LEG_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKind, KIND_LEFT_LEG_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKind, KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKind, KIND_LEFT_ARM_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKind, KIND_EXODIA_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    goto by_card;

bring_back_or_other:
    found = CALL(Selection_FindKindOf, player, KIND_SANGAN);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKindOf, player, KIND_WITCH_OF_THE_BLACK_FOREST);
    if ((int32_t)found >= 0) return found;
    return CALL(Selection_FindOther, KIND_EXODIA_THE_FORBIDDEN_ONE);

offer_pieces:
    found = CALL(Selection_FindKind, KIND_LEFT_LEG_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKind, KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKind, KIND_LEFT_ARM_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    return CALL(Selection_FindOther, KIND_EXODIA_THE_FORBIDDEN_ONE);

by_card:
    kind = CALL(Card_Kind, card) & 0xffff;
    if (kind > KIND_GRAVEROBBER) {
        if (kind > KIND_TEMPEST_DRAGON_RULER_OF_STORMS) {
            if (kind == KIND_SKULL_LAIR) goto give_up_weakest;
            goto strongest;
        }
        if (kind >= KIND_DARK_NECROFEAR) goto give_up_weakest;
        if (kind != KIND_SPEAR_CRETIN) goto strongest;
        if (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) != 0) goto strongest;
        if ((int32_t)count <= 0) return 0xffffffff;
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) == 0 && cards[i].id == (uint16_t)card) return i;
        }
        goto strongest;
    }
    if (kind == KIND_GRAVEROBBER) {
        for (int32_t k = (int32_t)count - 1; k >= 0; k--) {
            if (CALL(Selection_IsTaken, k) == 0 && cards[k].id == Cpu_GraverobberPick) return k;
        }
        goto wanted_kinds;
    }
    if (kind == KIND_MASK_OF_DARKNESS || kind == KIND_MAGICIAN_OF_FAITH) goto wanted_kinds;
    if (kind == KIND_SOUL_RELEASE) {
        i = 0;
        for (; i < count; i++) {
            if (CALL(Selection_IsTaken, i) == 0 && cards[i].owner != 1 - player) break;
        }
        count = i;
        if (i == 0) return 0xffffffff;
        goto strongest;
    }
    goto strongest;

wanted_kinds:
    /* the first card of the first kind on the list of wanted ones */
    for (uint32_t at = ADDR(Cpu_SelectionTable); at < ADDR(Cpu_GoodCards); at += 2) {
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) != 0) continue;
            if ((uint16_t)CALL(Card_Kind, cards[i].id) == *(uint16_t *)at) return i;
        }
    }
    goto strongest;

give_up_weakest: {
        int32_t lowest = -1;
        uint32_t weakest = 0xffffffff;
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) != 0) continue;
            uint32_t stat = best_stat(cards[i].id);
            if (lowest < 0 || (int32_t)stat < lowest) {
                lowest = (int32_t)stat;
                weakest = i;
            }
        }
        return weakest;
    }

strongest:
    if ((int32_t)count <= 0) return 0xffffffff;
    kind = CALL(Card_Kind, card) & 0xffff;
    if (kind != KIND_CALL_OF_THE_HAUNTED && kind != KIND_PREMATURE_BURIAL) {
        /* the strongest card that stands up to the other player's monsters */
        int32_t their_attack = 0;
        int32_t their_defense = 0;
        uint32_t best_value = 0;
        uint32_t pick = 0xffffffff;
        for (uint32_t place = 0; place < 5; place++) {
            int32_t stats[3];     /* level, attack, defense */
            CALL(Monster_CalcStats, 1 - player, place, stats);
            if (their_attack < stats[1]) their_attack = stats[1];
            if (their_defense < stats[2]) their_defense = stats[2];
        }
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) != 0) continue;
            uint32_t id = cards[i].id;
            uint32_t value = best_stat_to_take(id);
            if (best_value >= value) continue;
            if (their_attack <= (int32_t)(CALL(Card_Attack, id) & 0xffff)) {
                best_value = value;
                pick = i;
                continue;
            }
            if (their_defense < (int32_t)(CALL(Card_Attack, id) & 0xffff)) {
                best_value = value;
                pick = i;
                continue;
            }
            if (their_attack > (int32_t)(CALL(Card_Defense, id) & 0xffff)) continue;
            best_value = value;
            pick = i;
        }
        if ((int32_t)pick >= 0) return pick;
    }

    /* else the highest attack, else one at random */
    uint32_t highest = 0;
    uint32_t pick = 0xffffffff;
    uint32_t untaken = 0;
    if ((int32_t)count > 0) {
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) != 0) continue;
            uint32_t id = cards[i].id;
            if ((int32_t)highest < (int32_t)(CALL(Card_Attack, id) & 0xffff)) {
                highest = CALL(Card_Attack, id) & 0xffff;
                pick = i;
            }
            untaken++;
        }
        if ((int32_t)pick >= 0) return pick;
    }

    uint32_t skip = CALL(Rand_Range, untaken);
    for (i = 0; i < count; i++) {
        if (CALL(Selection_IsTaken, i) != 0) continue;
        if (skip == 0) return i;
        skip--;
    }
    return i;
}

/* fills the selection with up to maxCount cards, chosen by the computer */
GAME_FN(0x5afe10, CDECLCALL, uint32_t, Cpu_PickCards, (uint32_t player, uint32_t card, uint32_t reason, int32_t maxCount)) {
    uint32_t kind = CALL(Card_Kind, card);
    int32_t offered = (int32_t)CALL(Selection_Build, player, kind, reason & 0xffff);
    int32_t count = 0;

    if (maxCount > 0) {
        while (count < offered) {
            int32_t pick = (int32_t)CALL(Cpu_ChooseFromSelection, player, card, reason);
            if (pick < 0) break;
            CALL(Selection_Pick, pick);
            count++;
            CALL(Selection_SetNumber, pick, count);
            if (count >= maxCount) break;
        }
    }

    Dialog_Answer = (uint16_t)count;
    return (uint32_t)count;
}
