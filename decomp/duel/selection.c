/* The list of cards a player picks from */
#include "../types/cursor.h"
#include "../pictures.h"
#include "../types/std.h"

GAME_EMPTY_INIT(0x40c910, Selection_StaticInit)

/* fills the list of cards to pick from and shows it; reasons the computer handles itself go to Cpu_PickCard(s) */
GAME_FN(0x40c940, CDECLCALL, void, Selection_Open, (uint32_t player, int32_t why, uint32_t kind, uint32_t extra)) {
    SELECTION.player = player & 1;
    SELECTION.why = why;
    SELECTION.picked = 0;
    CALL(MemZero, &SELECTION.cards, sizeof(SELECTION.cards));
    CALL(MemZero, &SELECTION.marks, sizeof(SELECTION.marks));

    uint32_t computer_plays = ((((uint32_t)Duel_Seats >> 1) & 3u) >> (player & 31u)) & 1u;
    if (why < 6 || computer_plays == 0) {
        CALL(Selection_Build, player, kind, extra);

        uint32_t item = 0;
        uint32_t list = CALL(Mem_Alloc, 0x2b4);
        if (list != 0) {
            item = CALL(DuelList_Construct, list, player, (uint32_t)why);
        }

        uint32_t *pick_list = (uint32_t *)((uint8_t *)DuelField_Instance + 0x1304);
        VCALL(pick_list, 4);
        if (item != 0) {
            pick_list[1] = item;
            pick_list[3] = (uint32_t)pick_list;
            pick_list[2] = (uint32_t)pick_list;
        }
        return;
    }

    if (why == 6) {
        uint32_t card = CALL(Card_FromKind, kind);
        CALL(Cpu_PickCard, player, card, extra);
        return;
    }

    uint32_t max_count;
    if (why <= 0x16) {
        max_count = (uint32_t)(why - 6);
    } else {
        if (why < 0x18 || why > 0x27) {
            return;
        }
        max_count = (uint32_t)(why - 0x17);
    }

    uint32_t card = CALL(Card_FromKind, kind);
    CALL(Cpu_PickCards, player, card, extra, max_count);
}

/* 1 while the dialog on the duel field is open: its object answers through vtable slot 1 */
GAME_FN(0x40ca70, CDECLCALL, uint32_t, Selection_IsOpen, (void)) {
    uint32_t dialog = FIELD(uint32_t, DuelField_Instance, 0x1308);
    if (dialog != 0 && (VCALL(dialog, 4) & 0xff) != 0)
        return 1;
    return 0;
}

GAME_FN(0x40caa0, CDECLCALL, void, Selection_Pick, (uint32_t value)) {
    SELECTION.picked = value;
}

/* the card word the selection currently points at */
GAME_FN(0x40cab0, CDECLCALL, uint32_t, Table_GetEntry, (void)) {
    return (uint32_t)(uintptr_t)&SELECTION.cards[SELECTION.picked];
}

/* what the picked card was offered for, without the higher bits */
GAME_FN(0x40cac0, CDECLCALL, uint32_t, Selection_GetPickedType, (void)) {
    return SELECTION.marks[SELECTION.picked].reason & 0x1f;
}

GAME_FN(0x40cae0, CDECLCALL, uint32_t, Selection_GetCount, (void)) {
    return SELECTION.count;
}

/* a picked card's id, or 0 when for this reason only face-up cards of the player not on screen count and Card_IsFaceUp refuses */
GAME_FN(0x40caf0, CDECLCALL, uint32_t, Selection_GetCardValidated, (uint32_t index)) {
    uint32_t owner = SELECTION.cards[index].owner;

    if (SELECTION.why == 4 && owner == (~SEATS.viewer & 1)) {
        if (CALL(Card_IsFaceUp, owner, PLACE_BANISHED, index) == 0) {
            return 0;
        }
    }

    return SELECTION.cards[index].id;
}

/* collects the pick flags for one entry of the card selection */
GAME_FN(0x40cb50, CDECLCALL, uint32_t, Selection_BuildEntryFlags, (uint32_t idx)) {
    Card *card = &SELECTION.cards[idx];
    uint32_t reason = SELECTION.marks[idx].reason & 0x1f;
    uint32_t flags = reason;

    if (CALL(Card_IsMonster, card->id) && (reason == 0x10 || reason == 4)) {
        if (CALL(Card_CanBeRevived, card) == 0)
            flags |= 0x40;
        uint32_t where = (card->word >> 19) & 3;
        if (where == 1)
            flags |= 0x100;
        else if (where == 2)
            flags |= 0x80;
    }
    if (reason == 0x10) {
        uint32_t spot = CALL(Card_FindLocation, Card_Serial(card->word));
        if ((spot >> 8 & 0xff) == PLACE_BANISHED) {
            /* the index runs over both players' banished_how arrays, one Player apart in halfwords */
            uint32_t index = (spot >> 16) + sizeof(Player) / 2 * (spot & 1);
            uint8_t how = *(uint8_t *)(ADDR(Player_BanishedHow) + index * 2);
            if (how == 0x40) {
                flags |= 0x200;
            } else if (how == 0x80) {
                flags = (flags & 0x1f) | 0x400;
            }
        }
    }
    if ((~Duel_Seats & 1) == card->owner)
        return flags | 0x800;
    return flags & ~0x800u;
}

/* keeps the low five bits of the reason and sets when the card was picked */
GAME_FN(0x40cc60, CDECLCALL, int32_t, Selection_SetNumber, (int32_t index, uint32_t value)) {
    if (index < 0x80) {
        uint16_t *mark = (uint16_t *)&SELECTION.marks[index];
        *mark = (*mark & 0x1f) + (value << 8);
    }
    return index;
}

GAME_FN(0x40cc90, CDECLCALL, uint32_t, Selection_GetNumber, (uint32_t index)) {
    return SELECTION.marks[index].number;
}

/* picks the first card that was picked at the given number, 0xffff if there is none */
GAME_FN(0x40ccb0, CDECLCALL, void, Selection_FindIndexByNumber, (uint32_t number)) {
    uint32_t count = SELECTION.count;
    for (uint32_t i = 0; i < count; ++i) {
        if (SELECTION.marks[i].number == number) {
            SELECTION.picked = i;
            return;
        }
    }
    SELECTION.picked = 0xffff;
}

/* scans a global table for a matching high byte and returns an entry in a parallel array */
GAME_FN(0x40cd00, CDECLCALL, uint32_t, Selection_GetEntryByNumber, (uint32_t number)) {
    uint32_t count = GAME_VAR(uint32_t, ADDR(Selection_Count)) & 0xffff;
    uint32_t index = 0;

    if ((int32_t)count > 0) {
        uint16_t *table = &Selection_Marks;
        do {
            uint16_t entry = table[index];
            if (number == (uint32_t)(entry >> 8))
                break;
            index++;
        } while ((int32_t)index < (int32_t)count);
    }

    return ADDR(Selection_Cards) + index * 4;
}

GAME_FN(0x599e00, CDECLCALL, uint32_t, Grave_CanRevive, (uint32_t player, uint32_t index)) {
    return CALL(Card_CanBeRevived, &PLAYER_OF(player)->grave[index]);
}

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

/* whether the card at this spot of the selection was picked already */
GAME_FN(0x5afc10, CDECLCALL, uint32_t, Selection_IsTaken, (uint32_t index)) {
    int32_t number = (int32_t)CALL(Selection_GetNumber, index);
    return (uint32_t)(number > 0);
}

/* the first untaken card of the selection of this kind */
GAME_FN(0x5afc30, CDECLCALL, int32_t, Selection_FindKind, (uint32_t kind)) {
    uint16_t id = (uint16_t)CALL(Card_FromKind, kind);
    for (int32_t i = 0; i < (int32_t)SELECTION.count; i++) {
        if (CALL(Selection_IsTaken, (uint32_t)i) == 0 && SELECTION.cards[i].id == id)
            return i;
    }
    return -1;
}

/* an untaken card that isn't of the given kind, or any untaken one if there is no other */
GAME_FN(0x5afca0, CDECLCALL, int32_t, Selection_FindOther, (uint32_t kind)) {
    uint32_t id = CALL(Card_FromKind, kind) & 0xffff;

    int32_t eligible = 0;
    for (int32_t i = 0; i < (int32_t)SELECTION.count; i++) {
        if (CALL(Selection_IsTaken, i) == 0 && SELECTION.cards[i].id != id)
            eligible++;
    }

    if (eligible != 0) {
        int32_t pick = CALL(Rand_Range, eligible);
        for (int32_t i = 0; i < (int32_t)SELECTION.count; i++) {
            if (CALL(Selection_IsTaken, i) == 0 && SELECTION.cards[i].id != id) {
                if (pick == 0)
                    return i;
                pick--;
            }
        }
        return -1;
    }

    for (int32_t i = 0; i < (int32_t)SELECTION.count; i++) {
        if (CALL(Selection_IsTaken, i) == 0)
            return i;
    }
    return -1;
}

/* the first untaken card of this kind with the given owner bit */
GAME_FN(0x5afd90, CDECLCALL, int32_t, Selection_FindKindOf, (uint32_t owner, uint32_t kind)) {
    uint32_t id = CALL(Card_FromKind, kind) & 0xffff;
    int32_t count = (int32_t)SELECTION.count;

    for (int32_t i = 0; i < count; i++) {
        if (CALL(Selection_IsTaken, (uint32_t)i) != 0)
            continue;
        Card *card = &SELECTION.cards[i];
        if (card->id == id && card->owner == owner)
            return i;
    }
    return -1;
}
