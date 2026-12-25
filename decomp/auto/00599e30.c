#include "../types/duel.h"
#include "../pictures.h"

static uint32_t player_offset(uint32_t side) {
    return (side & 1) * 0xd44;
}

static uint32_t count_of(uint32_t counts, uint32_t side) {
    return GAME_VAR(uint8_t, counts + player_offset(side));
}

static uint32_t entry_of(uint32_t pile, uint32_t side, uint32_t idx) {
    return GAME_VAR(Card, pile + player_offset(side) + idx * 4).word;
}

static void add_card(uint32_t val, uint16_t type) {
    uint32_t count = Selection_Count;
    ((Card *)ADDR(Selection_Cards))[count].word = val;
    ((uint16_t *)ADDR(Selection_Marks))[count] = type;
    if (count < 0x7f) count++;
    Selection_Count = (uint16_t)count;
}

/* Fills the list of cards the player picks from: for a card kind, or a whole pile when kind is 0xffff */
GAME_FN(0x599e30, CDECLCALL, uint32_t, Selection_Build,
        (uint32_t player, uint32_t kind, uint32_t arg)) {
    uint32_t code = kind & 0xffff;
    int keep_toons = 0;
    int keep_parasites = 0;     /* these two skip the filters at the end */
    uint32_t made[2];

    Selection_Count = 0;

    if (code == 0xffff) {
        uint32_t side = player & 1;
        uint32_t type;      /* what the marks say about where a card came from */
        uint32_t pile;
        uint32_t pile_count;

        switch (arg) {
        case PLACE_FUSION:
            type = 8;
            pile_count = count_of(ADDR(Player_FusionCount), side);
            pile = ADDR(Player_Fusion);
            break;
        case PLACE_DECK:
            type = 2;
            pile_count = count_of(ADDR(Player_DeckCount), side);
            pile = ADDR(Player_Deck);
            break;
        case PLACE_GRAVE:
            type = 4;
            pile_count = count_of(ADDR(Player_GraveCount), side);
            pile = ADDR(Player_Grave);
            break;
        case PLACE_BANISHED:
            type = 0x10;
            pile_count = count_of(ADDR(Player_BanishedCount), side);
            pile = ADDR(Player_Banished);
            break;
        default:
            return 0;
        }

        Selection_Count = (uint16_t)pile_count;
        /* the callees can change the count, so it is re-read everywhere */
        for (uint32_t i = 0; i < Selection_Count; i++) {
            uint32_t dst = (uint32_t)(uintptr_t)((uint32_t *)ADDR(Selection_Cards) + i);
            uint32_t src = (uint32_t)(uintptr_t)((uint32_t *)(pile + player_offset(side)) + i);
            CALL(Card_Copy, dst, src);
            ((uint16_t *)ADDR(Selection_Marks))[i] = (uint16_t)type;
        }
        return Selection_Count;
    }

    switch (code) {
    case KIND_TIME_WIZARD: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_HandCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Hand), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Kind, id) == KIND_DARK_SAGE)
                add_card(entry_of(ADDR(Player_Hand), side, i), 1);
        }
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Kind, id) == KIND_DARK_SAGE)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_SANGAN: {
        keep_toons = 1;
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Type, id) < TYPE_TRAP &&
                (uint16_t)CALL(Card_Attack, id) <= 1500)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_MASK_OF_DARKNESS: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Type, id) == TYPE_TRAP)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_BIG_EYE: {
        keep_toons = 1;
        keep_parasites = 1;
        uint32_t side = player & 1;
        uint32_t count = count_of(ADDR(Player_DeckCount), side);
        uint32_t limit = count < 5 ? count : 5;
        for (uint32_t i = 0; i < limit; i++)
            add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        break;
    }
    case KIND_ELEGANT_EGOTIST: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_HandCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Hand), side, i);
            uint32_t found = (uint16_t)CALL(Card_Kind, card & 0xfff);
            if (found > KIND_WOLF && (found < KIND_TIGER_AXE || found == KIND_CYBER_HARPIE_LADY))
                add_card(entry_of(ADDR(Player_Hand), side, i), 1);
        }
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t found = (uint16_t)CALL(Card_Kind, card & 0xfff);
            if (found > KIND_WOLF && (found < KIND_TIGER_AXE || found == KIND_CYBER_HARPIE_LADY))
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_MONSTER_EYE: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            uint32_t found = (uint16_t)CALL(Card_Kind, card & 0xfff);
            if (found == KIND_POLYMERIZATION || found == KIND_SUPER_POLYMERIZATION)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_CYBER_STEIN:
    case KIND_GALE_DOGRA:
    case KIND_SUMMONER_OF_ILLUSIONS: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_FusionCount), side); i++)
            add_card(entry_of(ADDR(Player_Fusion), side, i), 8);
        break;
    }
    case KIND_THUNDER_DRAGON: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            if ((uint16_t)CALL(Card_Kind, card & 0xfff) == KIND_THUNDER_DRAGON)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_MAGICIAN_OF_FAITH: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            if ((uint16_t)CALL(Card_Type, card & 0xfff) == TYPE_SPELL)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_WITCH_OF_THE_BLACK_FOREST: {
        keep_toons = 1;
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Type, id) < TYPE_TRAP &&
                (uint16_t)CALL(Card_Defense, id) <= 1500)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_MAGICAL_HATS: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t id = card & 0xfff;
            if (CALL(Card_IsMonster, id) == 0) {
                uint32_t found = (uint16_t)CALL(Card_Kind, id);
                if (found < KIND_SPIRIT_MESSAGE_I || found > KIND_SPIRIT_MESSAGE_L)
                    add_card(entry_of(ADDR(Player_Deck), side, i), 2);
            }
        }
        break;
    }
    case KIND_POLYMERIZATION:
    case KIND_SUPER_POLYMERIZATION:
    case KIND_FUSION_GATE: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_FusionCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Fusion), side, i);
            uint32_t id = card & 0xfff;
            if (CALL(Fusion_CanMake, player, id, (uint32_t)(uintptr_t)made) != 0)
                add_card(entry_of(ADDR(Player_Fusion), side, i), 8);
        }
        break;
    }
    case KIND_MONSTER_REBORN: {
        for (uint32_t turn = 0; turn < 2; turn++) {
            uint32_t other = turn ^ player;
            uint32_t side = other & 1;
            for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
                uint32_t card = entry_of(ADDR(Player_Grave), side, i);
                uint32_t id = card & 0xfff;
                if ((uint16_t)CALL(Card_Type, id) < TYPE_TRAP &&
                    CALL(Grave_CanRevive, other, i) != 0)
                    add_card(entry_of(ADDR(Player_Grave), side, i), 4);
            }
        }
        break;
    }
    case KIND_GRAVEDIGGER_GHOUL: {
        keep_toons = 1;
        uint32_t side = (~player) & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            if (CALL(Card_IsMonster, card & 0xfff) != 0)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_ANCIENT_TELESCOPE: {
        keep_toons = 1;
        keep_parasites = 1;
        uint32_t side = (~player) & 1;
        uint32_t count = count_of(ADDR(Player_DeckCount), side);
        uint32_t limit = count < 5 ? count : 5;
        for (uint32_t i = 0; i < limit; i++)
            add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        break;
    }
    case KIND_SOUL_RELEASE: {
        keep_toons = 1;
        uint32_t side = (~player) & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++)
            add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++)
            add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        break;
    }
    case KIND_FUSION_SAGE: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t found = (uint16_t)CALL(Card_Kind, card & 0xfff);
            if (found == KIND_POLYMERIZATION || found == KIND_SUPER_POLYMERIZATION)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_LAST_WILL: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Type, id) < TYPE_TRAP &&
                (uint16_t)CALL(Card_Attack, id) <= 1500 &&
                CALL(Player_CanSummonSpecially, player, id) != 0)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_PAINFUL_CHOICE: {
        keep_toons = 1;
        if (arg == 0) {
            uint32_t side = player & 1;
            for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        } else {
            uint32_t side = (~player) & 1;
            uint32_t count = count_of(ADDR(Player_DeckCount), side);
            for (uint32_t k = 0; k < 5; k++) {
                uint32_t wanted = (&Question_Arg2)[k];
                uint32_t idx = 0;
                if (count != 0) {
                    for (; idx < count; idx++) {
                        if ((entry_of(ADDR(Player_Deck), side, idx) & 0xfff) == wanted)
                            break;
                    }
                }
                add_card(entry_of(ADDR(Player_Deck), side, idx), 2);
            }
        }
        break;
    }
    case KIND_GRAVEROBBER: {
        uint32_t side = (~player) & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            if ((uint16_t)CALL(Card_Type, card & 0xfff) == TYPE_SPELL)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_CALL_OF_THE_HAUNTED:
    case KIND_THE_SHALLOW_GRAVE:
    case KIND_PREMATURE_BURIAL:
    case KIND_GILASAURUS: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Type, id) < TYPE_TRAP &&
                CALL(Grave_CanRevive, player, i) != 0)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_GIANT_RAT:
    case KIND_UFO_TURTLE:
    case KIND_SHINING_ANGEL:
    case KIND_MOTHER_GRIZZLY:
    case KIND_FLYING_KAMAKIRI_1:
    case KIND_MYSTIC_TOMATO: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Type, id) < TYPE_TRAP &&
                (uint16_t)CALL(Card_Attack, id) <= 1500) {
                uint16_t found = (uint16_t)CALL(Card_Attribute, id);
                int wanted = 0;
                switch (code) {
                case KIND_GIANT_RAT: wanted = (found == 5); break;
                case KIND_UFO_TURTLE: wanted = (found == 4); break;
                case KIND_SHINING_ANGEL: wanted = (found == 1); break;
                case KIND_MOTHER_GRIZZLY: wanted = (found == 3); break;
                case KIND_FLYING_KAMAKIRI_1: wanted = (found == 6); break;
                case KIND_MYSTIC_TOMATO: wanted = (found == 2); break;
                }
                if (CALL(Player_CanSummonSpecially, player, id) != 0 && wanted)
                    add_card(entry_of(ADDR(Player_Deck), side, i), 2);
            }
        }
        break;
    }
    case KIND_SENJU_OF_THE_THOUSAND_HANDS: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Type, id) < TYPE_TRAP &&
                (uint16_t)CALL(Card_Frame, id) == 3)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_GIANT_GERM:
    case KIND_NIMBLE_MOMONGA:
    case KIND_GRAVEKEEPERS_SPY: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            if ((uint16_t)CALL(Card_Kind, card & 0xfff) == (uint16_t)kind)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_SPEAR_CRETIN: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            uint32_t id = card & 0xfff;
            if (CALL(Card_IsMonster, id) != 0 &&
                CALL(Grave_CanRevive, player, i) != 0) {
                uint32_t other = ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2;
                if (other != arg)
                    add_card(entry_of(ADDR(Player_Grave), side, i), 4);
            }
        }
        break;
    }
    case KIND_SONIC_BIRD: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Type, id) == TYPE_SPELL &&
                (uint16_t)CALL(Card_SpellIcon, id) == 6)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_BACKUP_SOLDIER: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            uint32_t id = card & 0xfff;
            if (CALL(Card_IsMonster, id) != 0 &&
                (uint16_t)CALL(Card_Attack, id) <= 1500 &&
                CALL(Card_IsEffectMonster, id) == 0)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_DARK_SAGE: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            if ((uint16_t)CALL(Card_Type, card & 0xfff) == TYPE_SPELL)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_DARK_MAGIC_CURTAIN: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t found = (uint16_t)CALL(Card_Kind, card & 0xfff);
            if (found == KIND_DARK_MAGICIAN || found == KIND_SKILLED_DARK_MAGICIAN || found == KIND_DARK_ERADICATOR_WARLOCK)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_BERFOMET: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            if ((uint16_t)CALL(Card_Kind, card & 0xfff) == KIND_GAZELLE_THE_KING_OF_MYTHICAL_BEASTS)
                add_card(entry_of(ADDR(Player_Deck), side, i), 2);
        }
        break;
    }
    case KIND_CHIMERA_THE_FLYING_MYTHICAL_BEAST: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            uint32_t found = (uint16_t)CALL(Card_Kind, card & 0xfff);
            if (found == KIND_GAZELLE_THE_KING_OF_MYTHICAL_BEASTS || found == KIND_BERFOMET)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_INSECT_IMITATION: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Type, id) == 10) {
                uint32_t found = (uint32_t)(uint16_t)CALL(Card_Level, id);
                if (found == arg && CALL(Player_CanSummonSpecially, player, id) != 0)
                    add_card(entry_of(ADDR(Player_Deck), side, i), 2);
            }
        }
        break;
    }
    case KIND_DRILL_BUG: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_DeckCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Deck), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Kind, id) == KIND_PARASITE_PARACIDE) {
                uint32_t ptr = (uint32_t)(uintptr_t)((uint32_t *)(ADDR(Player_Deck) + player_offset(side)) + i);
                if (CALL(Hand_IsParasite, player, ptr) == 0)
                    add_card(entry_of(ADDR(Player_Deck), side, i), 2);
            }
        }
        break;
    }
    case KIND_CHOSEN_ONE: {
        keep_toons = 1;
        uint32_t side = (~player) & 1;
        for (uint32_t k = 0; k < 3; k++) {
            uint32_t idx = *(uint16_t *)(ADDR(Question_Arg2) + k * 2);
            add_card(entry_of(ADDR(Player_Hand), side, idx), 1);
        }
        break;
    }
    case KIND_MONSTER_REINCARNATION:
    case KIND_LADY_PANTHER:
    case KIND_CRIMSON_SENTRY:
    case KIND_THE_FORGIVING_MAIDEN: {
        keep_toons = 1;
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            if (CALL(Card_IsMonster, card & 0xfff) != 0 && (card & 0x200000) != 0)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_EMPEROR_SEM: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            if ((uint16_t)CALL(Card_Type, card & 0xfff) == TYPE_SPELL &&
                (entry_of(ADDR(Player_Grave), side, i) & 0x400000) != 0)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_KYCOO_THE_GHOST_DESTROYER: {
        keep_toons = 1;
        uint32_t side = (~player) & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            if (CALL(Card_IsMonster, card & 0xfff) != 0)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_BAZOO_THE_SOUL_EATER: {
        keep_toons = 1;
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            if ((uint16_t)CALL(Card_Type, card & 0xfff) < TYPE_TRAP)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_DARK_NECROFEAR: {
        keep_toons = 1;
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            if ((uint16_t)CALL(Card_Type, card & 0xfff) == 3)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
    case KIND_BLASTER_DRAGON_RULER_OF_INFERNOS:
    case KIND_TIDAL_DRAGON_RULER_OF_WATERFALLS:
    case KIND_REDOX_DRAGON_RULER_OF_BOULDERS:
    case KIND_TEMPEST_DRAGON_RULER_OF_STORMS: {
        keep_toons = 1;
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Type, id) < TYPE_TRAP) {
                uint32_t picture = CALL(Card_FromKind, kind);
                uint16_t wanted = (uint16_t)CALL(Card_Attribute, picture);
                uint16_t attribute = (uint16_t)CALL(Card_Attribute, id);
                if (wanted == attribute)
                    add_card(entry_of(ADDR(Player_Grave), side, i), 4);
            }
        }
        break;
    }
    case KIND_WROUGHTWEILER: {
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            if ((card & 0x180000) == 0x100000)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_SKULL_LAIR: {
        keep_toons = 1;
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Grave), side, i);
            if ((uint16_t)CALL(Card_Type, card & 0xfff) < TYPE_TRAP)
                add_card(entry_of(ADDR(Player_Grave), side, i), 4);
        }
        break;
    }
    case KIND_DE_FUSION: {
        int32_t k = (int32_t)CALL(Fusion_CountMaterials, arg) - 1;
        if (k >= 0) {
            uint32_t side = player & 1;
            uint32_t have_substitute = 0;
            do {
                int pushed = 0;
                if (count_of(ADDR(Player_GraveCount), side) != 0) {
                    for (uint32_t i = 0; i < count_of(ADDR(Player_GraveCount), side); i++) {
                        uint32_t card = entry_of(ADDR(Player_Grave), side, i);
                        uint32_t id = card & 0xfff;
                        if (CALL(Grave_CanRevive, player, i) != 0 &&
                            (entry_of(ADDR(Player_Grave), side, i) & 0x180000) != 0) {
                            uint32_t material = CALL(Fusion_GetMaterial, arg, k);
                            if (CALL(Card_SameName, id, material) != 0) {
                                uint32_t total = Selection_Count;
                                uint32_t j = 0;
                                if (total != 0) {
                                    uint32_t *ids = (uint32_t *)ADDR(Selection_Cards);
                                    for (; j < total; j++) {
                                        if (ids[j] == entry_of(ADDR(Player_Grave), side, i)) break;
                                    }
                                }
                                if (j == total) {
                                    add_card(entry_of(ADDR(Player_Grave), side, i), 4);
                                    pushed = 1;
                                    break;
                                }
                            }
                        }
                    }
                    if (!pushed && have_substitute == 0) {
                        for (uint32_t n = 0; n < count_of(ADDR(Player_GraveCount), side); n++) {
                            uint32_t other_card = entry_of(ADDR(Player_Grave), side, n);
                            uint32_t other_id = other_card & 0xfff;
                            if (CALL(Grave_CanRevive, player, n) != 0 &&
                                (entry_of(ADDR(Player_Grave), side, n) & 0x180000) != 0) {
                                if (CALL(Card_IsFusionSubstitute, other_id) != 0) {
                                    have_substitute = 1;
                                    add_card(entry_of(ADDR(Player_Grave), side, n), 4);
                                    break;
                                }
                            }
                        }
                    }
                }
                k--;
            } while (k >= 0);
        }
        break;
    }
    case KIND_BURIAL_FROM_A_DIFFERENT_DIMENSION: {
        keep_toons = 1;
        uint32_t side = player & 1;
        for (uint32_t i = 0; i < count_of(ADDR(Player_BanishedCount), side); i++) {
            uint32_t card = entry_of(ADDR(Player_Banished), side, i);
            uint32_t id = card & 0xfff;
            if ((uint16_t)CALL(Card_Type, id) < TYPE_TRAP) {
                uint8_t how = GAME_VAR(uint8_t, ADDR(Player_BanishedHow) + player_offset(side) + i * 2);
                if (how != 0x80)
                    add_card(card, 0x10);
            }
        }
        break;
    }
    default:
        break;
    }

    {
        volatile uint16_t *count = (volatile uint16_t *)ADDR(Selection_Count);
        if (*count == 0)
            return 0;

        uint32_t *cards = (uint32_t *)ADDR(Selection_Cards);
        uint16_t *marks = (uint16_t *)ADDR(Selection_Marks);

        /* toon cards can only be picked with Toon World */
        if (!keep_toons && CALL(Player_HasToonWorld, player) == 0) {
            uint32_t i = 0;
            while (i < *count) {
                if (CALL(Card_IsToon, cards[i] & 0xfff) != 0) {
                    for (int32_t j = (int32_t)i; j < (int32_t)*count - 1; j++) {
                        cards[j] = cards[j + 1];
                        marks[j] = marks[j + 1];
                    }
                    (*count)--;
                } else {
                    i++;
                }
            }
        }

        /* nor can a deck card that Hand_IsParasite reports */
        if (!keep_parasites) {
            uint32_t i = 0;
            while (i < *count) {
                if (marks[i] == 2 &&
                    CALL(Hand_IsParasite, player,
                               cards + i) != 0) {
                    for (uint32_t j = i; j < *count; j++) {
                        cards[j] = cards[j + 1];
                        marks[j] = marks[j + 1];
                    }
                    (*count)--;
                } else {
                    i++;
                }
            }
        }

        return *count;
    }
}
