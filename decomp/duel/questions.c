/* Questions to a player: discard, pick a card, yes or no */
#include "../types/cursor.h"
#include "../types/net.h"

/* 1 when a card was discarded or none fits. Flags: 1 monsters, 4 no spells, 8 spells only, 0x10 as a cost */
GAME_FN(0x5a8e10, CDECLCALL, uint32_t, Discard_PickCard, (uint32_t flags)) {
    uint32_t monsters = flags & 1;
    uint32_t to_grave = flags & 2;
    uint32_t no_spells = flags & 4;
    uint32_t spells_only = flags & 8;
    uint32_t as_cost = flags & 0x10;
    uint32_t player = SEATS.viewer;

    if (PLAYER_OF(player)->hand_count == 0)
        return 1;

    for (uint32_t i = 0; i < PLAYER_OF(player)->hand_count; i++) {
        Card *card = &PLAYER_OF(player)->hand[i];
        uint32_t kind = card->id;
        if (kind != 0
            && (monsters == 0 || CALL(Card_IsMonster, kind) != 0)
            && (spells_only == 0 || (uint16_t)CALL(Card_Type, kind) == TYPE_SPELL)
            && (no_spells == 0 || (uint16_t)CALL(Card_Type, kind) != TYPE_SPELL)
            && CALL(Hand_IsParasite, player, card) == 0) {
            if (CALL(Pick_ClickedOn, 1) == 0)
                return 0;
            Card *picked = &PLAYER_OF(player)->hand[Cursor_Index];
            uint32_t picked_kind = picked->id;
            uint32_t fits = 1;
            if (monsters != 0 && CALL(Card_IsMonster, picked_kind) == 0)
                fits = 0;
            if (spells_only != 0 && (uint16_t)CALL(Card_Type, picked_kind) != TYPE_SPELL)
                fits = 0;
            if (no_spells != 0 && (uint16_t)CALL(Card_Type, picked_kind) == TYPE_SPELL)
                fits = 0;
            if (CALL(Hand_IsParasite, player, picked) == 0 && fits && CALL(Pick_IsConfirmed) != 0) {
                if (as_cost != 0) {
                    CALL(Hand_Use, player, Cursor_Index);
                    return 1;
                }
                CALL(Hand_Discard, player, Cursor_Index, to_grave);
                return 1;
            }
            return 0;
        }
    }
    return 1;
}

GAME_FN(0x5a9050, CDECLCALL, uint32_t, Discard_GetLeft, (void)) {
    return Discard_Left & 0xff;
}

/* one step of the discard question: lets a card be picked and counts down when one was taken */
GAME_FN(0x5a9060, CDECLCALL, uint32_t, Discard_Step, (void)) {
    if ((Command_State & 0x4000) == 0 && Event_Count == 0) {
        uint32_t player = SEATS.viewer;
        if (PLAYER_OF(player)->hand_count == 0)
            return 1;
        if ((Discard_Left & 0xff) == 0)
            return 1;
        if (CALL(Discard_PickCard, Question_Arg2) != 0) {
            uint32_t left = Discard_Left;
            Discard_Left = (left & 0xffffff00) | ((left - 1) & 0xff);
        }
    }
    return 0;
}

/* Asks a player to discard a card, or the computer picks one */
GAME_FN(0x5a90e0, CDECLCALL, uint32_t, Ask_Discard, (uint32_t player, uint32_t count, uint32_t filter, uint32_t to_grave)) {
    if (PLAYER_OF(player)->hand_count == 0)
        return 1;

    uint32_t step = (DUEL.question.state >> 9) & 0x7f;
    if (step == 0) {
        Discard_Left = (Discard_Left & ~0xffu) | (count & 0xff);
    } else if (step == 1) {
        if (!IS_COMPUTER(player)) {
            CALL(Cursor_Set, player, PLACE_HAND, 0);
            CALL(Dialog_SetText, STR(0xeb, "Discard from your hand."));
            CALL(Dialog_SetKind, DIALOG_DISCARD, 0);
        } else if ((Discard_Left & 0xff) != 0) {
            int32_t pick = (int32_t)CALL(Cpu_PickDiscardOf, player, filter, 0, 0);
            CALL(Hand_Discard, player, pick, to_grave);
            uint32_t left = Discard_Left;
            Discard_Left = left ^ (((left - 1) ^ left) & 0xff);
            return 0;
        }
    } else {
        return 1;
    }

    uint16_t state = DUEL.question.state;
    DUEL.question.state = (uint16_t)(((state & 0xfe00) + 0x200) ^ (state & 0x1ff));
    return 0;
}

/* The discard question when the discard is a cost */
GAME_FN(0x5a91f0, CDECLCALL, uint32_t, Ask_DiscardCost, (uint32_t player, uint32_t count, uint32_t filter, uint32_t exclude, uint32_t require)) {
    uint32_t state = GAME_VAR(uint32_t, ADDR(Question_State));
    uint32_t step = (state & 0xffff) >> 9;

    if (step == 0) {
        uint32_t left = Discard_Left;
        Discard_Left = left ^ ((left ^ count) & 0xff);
    } else if (step == 1) {
        if (!IS_COMPUTER(player)) {
            CALL(Cursor_Set, player, PLACE_HAND, 0);
            CALL(Dialog_SetText, STR(0xeb, "Discard from your hand."));
            CALL(Dialog_SetKind, DIALOG_DISCARD, 0);
            state = GAME_VAR(uint32_t, ADDR(Question_State));
        } else if ((Discard_Left & 0xff) != 0) {
            int32_t pick = (int32_t)CALL(Cpu_PickDiscardOf, player, filter, exclude, require);
            CALL(Hand_Use, player, pick);
            uint32_t left = Discard_Left;
            Discard_Left = left ^ (((left - 1) ^ left) & 0xff);
            return 0;
        }
    } else {
        return 1;
    }

    Question_State = (uint16_t)(((state & 0xfe00) + 0x200) ^ (state & 0x1ff));
    return 0;
}

/* Asks the player to discard a random card of their hand, one card per call */
GAME_FN(0x5a92d0, CDECLCALL, uint32_t, Ask_DiscardRandom, (uint32_t player, uint32_t to_grave, uint32_t count)) {
    uint32_t side = player & 1;
    uint16_t counts = FIELD(uint16_t, (void *)ADDR(Player_HandCount), side * 0xd44);

    if ((uint8_t)counts == 0)
        return 1;

    uint16_t state = Question_State;

    if ((state & 0xfe00) == 0) {
        uint32_t left = Discard_Left;
        Discard_Left = left ^ ((left ^ count) & 0xff);
        uint32_t new_state = ((state & 0xfe00) + 0x200) ^ (state & 0x1ff);
        Question_State = (uint16_t)new_state;
        return 0;
    }

    if ((Discard_Left & 0xff) == 0)
        return 1;

    uint32_t pick = CALL(Rand_Range, (uint32_t)(counts & 0xff));

    CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_RANDOM_PICK), 0, 0, 0);
    CALL(Event_Post, EVENT_OF(player, EVENT_LOOK_AT_CARD), player, ((pick & 0xff) << 8) | PLACE_HAND, 0);
    CALL(Hand_Discard, player, pick, to_grave);

    uint32_t left = Discard_Left;
    Discard_Left = left ^ (((left - 1) ^ left) & 0xff);
    return 0;
}

/* Picks a random card of a player's hand, shows it, and banishes it or records which one it was */
GAME_FN(0x5a93c0, CDECLCALL, uint32_t, Ask_RandomHandCard, (uint32_t player, uint32_t how, uint32_t count)) {
    Player *self = PLAYER_OF(player);
    if (self->hand_count == 0)
        return 1;

    if (DUEL.question.step != 0) {
        if ((Discard_Left & 0xff) == 0)
            return 1;

        int32_t pick = (int32_t)CALL(Rand_Range, self->hand_count);
        CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_RANDOM_PICK), 0, 0, 0);
        CALL(Event_Post, EVENT_OF(player, EVENT_LOOK_AT_CARD), player, (pick & 0xff) << 8 | PLACE_HAND, 0);

        if (count == 0) {
            DUEL.question.results[0] = (uint16_t)pick;
            return 1;
        }
        CALL(Card_Banish, player, &self->hand[pick], how != 0);

        uint32_t left = Discard_Left;
        Discard_Left = left ^ (((left - 1) ^ left) & 0xff);
        return 0;
    }

    uint32_t left = Discard_Left;
    uint16_t state = DUEL.question.state;
    Discard_Left = left ^ (((count != 0 ? count : 1) ^ left) & 0xff);
    DUEL.question.state = (uint16_t)(((state & 0xfe00) + 0x200) ^ (state & 0x1ff));
    return 0;
}

static uint16_t state_advance(uint16_t w) {
    return (uint16_t)((((uint32_t)w & 0xfe00u) + 0x200u) ^ ((uint32_t)w & 0x1ffu));
}

static uint16_t state_backward(uint16_t w) {
    uint32_t inv = (~(uint32_t)w) & 0x1ffu;
    uint32_t hi = ((uint32_t)w & 0xfe00u) - 1u;
    return (uint16_t)(inv ^ hi);
}

/* has the player pick monsters to tribute, count of them (0: only picks one), never the one at skip_spot */
GAME_FN(0x5a9500, CDECLCALL, uint32_t, Ask_Tribute, (uint32_t player, uint32_t skip_spot, uint32_t count)) {
    uint16_t w = Question_State;
    uint32_t state = ((uint32_t)w) >> 9;

    switch (state) {
    case 0:
        if (CALL(Field_CountTributes, player, skip_spot) == 0) {
            return 1;
        }
        {
            uint32_t old = Discard_Left;
            Discard_Left = old ^ ((old ^ count) & 0xffu);
        }
        w = Question_State;
        Question_State = state_advance(w);
        return 0;

    case 1:
        {
            uint32_t v = (((uint32_t)Duel_Seats) >> 1) & 3u;
            uint32_t shifted = v >> (player & 0x1fu);
            if ((shifted & 1u) == 0) {
                CALL(Dialog_SetText, 0xecu);
            }
        }
        w = Question_State;
        Question_State = state_advance(w);
        return 0;

    case 2:
        {
            uint32_t v = (((uint32_t)Duel_Seats) >> 1) & 3u;
            uint32_t shifted = v >> (player & 0x1fu);
            if (shifted & 1u) {
                uint32_t r = CALL(Cpu_PickTribute, player, skip_spot, 0);
                Question_Result = (uint16_t)r;
                w = Question_State;
                Question_State = state_advance(w);
                return 0;
            }
        }
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, 0xf000f0u) != 0) {
            uint32_t b = Cursor_Place;
            uint32_t c = Cursor_Index;
            uint32_t a = Cursor_Player;
            uint32_t sum = c + b;
            uint32_t r = CALL(Place_CanTribute, player, a, sum);
            if (r != 0) {
                uint32_t lowb = sum & 0xffu;
                uint32_t combined = (lowb << 8) | (a & 0xffu);
                if (combined != skip_spot) {
                    if (CALL(Pick_IsConfirmed) != 0) {
                        Question_Result = (uint16_t)combined;
                        w = Question_State;
                        Question_State = state_advance(w);
                    }
                }
            }
        }
        if ((Input_Pressed & 0x102u) != 0) {
            w = Question_State;
            Question_State = state_backward(w);
        }
        return 0;

    case 3:
        if (count != 0) {
            uint32_t lo = GAME_VAR(uint8_t, ADDR(Question_Result));
            uint32_t hi = Question_ResultHigh;
            CALL(Place_Tribute, lo, hi);
        }
        {
            uint32_t old = Discard_Left;
            if ((old & 0xffu) <= 1u) {
                return 1;
            }
            Discard_Left = old ^ (((old - 1u) ^ old) & 0xffu);
        }
        w = Question_State;
        Question_State = state_backward(w);
        return 0;

    default:
        return 0;
    }
}

/* reads the spot the pick ended with into the question's results, and finishes the question */
static uint32_t take_picked_card(void) {
    uint32_t value = *(uint32_t *)CALL(Table_GetEntry);
    Question_Result = (uint16_t)value;
    Question_Result2 = (uint16_t)(value >> 16);
    return 1;
}

/* The Shallow Grave, Spear Cretin and Gilasaurus */
GAME_FN(0x5a9750, CDECLCALL, uint32_t, Ask_SummonFromGrave, (uint32_t player, uint32_t card, uint32_t extra)) {
    switch (DUEL.question.step) {
    case 0:
        if (IS_COMPUTER(player)) {
            CALL(Cpu_PickCard, player, card, extra);
            return take_picked_card();
        }
        {
            uint32_t kind = CALL(Card_Kind, card) & 0xffff;
            if (kind == KIND_SPEAR_CRETIN || kind == KIND_GILASAURUS) {
                CALL(Dialog_SetText, 0xf0);
            } else if (kind == KIND_THE_SHALLOW_GRAVE) {
                CALL(Dialog_SetText, 0xef);
            } else {
                return 1;
            }
        }
        break;

    case 1:
        CALL(Selection_Open, player, 6, CALL(Card_Kind, card) & 0xffff, extra & 0xffff);
        break;

    default:
        return take_picked_card();
    }
    DUEL.question.step++;
    return 0;
}

/* Asks for a monster type: DNA Surgery picks a type the player has a card of, The Regulation of Tribe
 * takes the type of the other player's best monster */
GAME_FN(0x5a9870, CDECLCALL, uint32_t, Ask_MonsterType, (uint32_t player, uint32_t card_word)) {
    if ((GAME_VAR(uint32_t, ADDR(Question_State)) & 0xfe00u) != 0) {
        Question_Result = Dialog_Answer;
        return 1;
    }

    if (!IS_COMPUTER(player)) {
        CALL(Dialog_SetText, KIND_SKULL_FLAME);
        CALL(Dialog_SetKind, DIALOG_MONSTER_TYPE, 0);
    } else {
        uint16_t kind = (uint16_t)CALL(Card_Kind, card_word);
        uint16_t type = 0;

        if (kind == KIND_DNA_SURGERY) {
            if (CALL(Player_HasKindAnywhere, player, KIND_INSECT_BARRIER) != 0) type = 10;
            if (CALL(Player_HasKindAnywhere, player, KIND_KINETIC_SOLDIER) != 0) type = 15;
            Dialog_Answer = type - 1;
        } else if (kind == KIND_THE_REGULATION_OF_TRIBE) {
            int32_t picked = (int32_t)CALL(Cpu_PickBestMonster, player, 1u - player, -1, 1, 0);

            if (picked >= 0) {
                uint32_t parity = (0xffffffffu - player) & 1u;
                uint32_t offset = (uint32_t)picked * 0x90u + parity * 0xd44u;
                uint32_t word = FIELD(uint16_t, (void *)ADDR(Place_Card), offset) & 0xfffu;
                type = (uint16_t)CALL(Card_Type, word);
            }
            Dialog_Answer = type - 1;
        }
    }

    uint32_t state = GAME_VAR(uint32_t, ADDR(Question_State));
    Question_State = (uint16_t)(((state & 0xfe00u) + 0x200u) ^ (state & 0x1ffu));

    return 0;
}

/* Asks a player for attributes: a human gets a dialog, the computer picks them from its best monsters */
GAME_FN(0x5a99c0, CDECLCALL, uint32_t, Ask_Attribute, (uint32_t player, uint32_t request)) {
    if (!IS_COMPUTER(player)) {
        uint16_t state = Question_State;
        if ((state & 0xfe00) != 0) {
            Question_Result = Dialog_Answer;
            return 1;
        }
        CALL(Dialog_SetText, STR(0xf2, "Select @3Attribute@0."));
        CALL(Dialog_SetKind, DIALOG_ATTRIBUTES, request);
        state = Question_State;
        Question_State = (uint16_t)(((state & 0xfe00) + 0x200) ^ (state & 0x1ff));
        return 0;
    }

    uint32_t wanted = (request >> 8) & 0xff;
    uint32_t needed = request & 0xff;
    int32_t slot = -1;
    Dialog_Answer = 0;
    uint32_t opponent = 1 - player;
    int32_t tries = 2;
    do {
        slot = (int32_t)CALL(Cpu_PickBestMonster, player, opponent, slot, 1, 0);
        if (slot >= 0) {
            uint32_t owner = (uint32_t)((-1 - player) & 1);
            uint16_t card_word = FIELD(uint16_t, (void *)ADDR(Place_Card), (uint32_t)slot * 0x90 + owner * 0xd44);
            uint32_t attribute = CALL(Card_Attribute, (uint32_t)(card_word & 0xfff)) & 0xffff;
            if (attribute > 0 && attribute < 7) {
                uint32_t bit = 1u << ((attribute - 1) & 31);
                if ((wanted & bit) != 0 && needed != 0) {
                    Dialog_Answer |= (uint16_t)bit;
                    wanted ^= bit;
                    needed--;
                }
            }
        }
    } while (--tries != 0);

    if ((int32_t)needed > 0) {
        int32_t count = (int32_t)needed;
        do {
            int32_t start = (int32_t)CALL(Rand_Range, 6);
            int32_t offset = 0;
            for (;;) {
                uint32_t bit = 1u << (((offset + start) % 6) & 31);
                if ((wanted & bit) != 0) {
                    Dialog_Answer |= (uint16_t)bit;
                    wanted ^= bit;
                    break;
                }
                offset++;
                if (offset >= 6) break;
            }
            count--;
        } while (count != 0);
    }

    Question_Result = Dialog_Answer;
    return 1;
}

static void AdvanceState(void) {
    uint32_t s = Question_State;
    uint32_t v = (((s & 0xfe00u) + 0x200u) ^ (s & 0x1ffu)) & 0xffffu;
    Question_State = (uint16_t)v;
}

static void AdvanceStateSpecial(void) {
    uint32_t s = Question_State;
    uint32_t v = ((~s) & 0x1ffu) ^ ((s & 0xfe00u) - 1u);
    Question_State = (uint16_t)v;
}

GAME_FN(0x5a9b50, CDECLCALL, uint32_t, Ask_OpponentsHandCard, (uint32_t player)) {
    uint32_t state = Question_State;

    switch (state >> 9) {
    case 0: {
        uint32_t b = Duel_Seats;
        uint32_t bit = (((b >> 1) & 3u) >> (player & 31u)) & 1u;
        if (bit == 0u) {
            CALL(Dialog_SetText, 0xf4u);
        }
        AdvanceState();
        return 0;
    }
    case 1: {
        CALL(Player_ChangeFlag, 1u - player, 3u, 1u);
        CALL(Player_ChangeFlag, 1u - player, 4u, 1u);
        CALL(Hint_WrongTarget);

        uint32_t b = Duel_Seats;
        uint32_t bit = (((b >> 1) & 3u) >> (player & 31u)) & 1u;
        if (bit != 0u) {
            uint32_t r = CALL(Cpu_PickOpponentsHandCard, player);
            Question_Result = (uint16_t)r;
            AdvanceState();
            return 0;
        }

        uint32_t r = CALL(Pick_ClickedOn, 0x10000u);
        if (r == 0u) {
            if ((Input_Pressed & 0x102u) != 0u) {
                AdvanceStateSpecial();
            }
            return 0;
        }

        r = CALL(Pick_IsConfirmed);
        if (r != 0u) {
            CALL(Sound_PlayMenu, 1u);
            Question_Result = GAME_VAR(uint16_t, ADDR(Cursor_Index));
            AdvanceState();
            return 0;
        }
        return 0;
    }
    case 2: {
        uint32_t a1 = (player != 0u) ? 0x8008u : 0x0008u;
        uint32_t a2 = 1u - player;
        uint32_t a3 = ((uint32_t)GAME_VAR(uint8_t, ADDR(Question_Result)) << 8) | 0x0bu;
        CALL(Event_Post, a1, a2, a3, 0u);
        AdvanceState();
        return 0;
    }
    case 3: {
        uint32_t r = CALL(Player_HandIsShown, player);
        CALL(Player_ChangeFlag, 1u - player, 3u, r);
        return 1;
    }
    default:
        return 1;
    }
}

/* the question's step is bits 9 to 15 of Question_State */
static uint16_t one_step_on(uint32_t state)
{
    return (uint16_t)(((state & 0xfe00) + 0x200) ^ (state & 0x1ff));
}

static uint16_t one_step_back(uint32_t state)
{
    return (uint16_t)((~state & 0x1ff) ^ ((state & 0xfe00) - 1));
}

/* The Forceful Sentry, Dust Tornado and Major Riot: a card is picked from the player's hand */
GAME_FN(0x5a9d20, CDECLCALL, uint32_t, Ask_HandCard, (uint32_t player, uint32_t card)) {
    uint32_t state = GAME_VAR(uint32_t, ADDR(Question_State));
    switch ((uint16_t)state >> 9) {
    case 0:
        if (!IS_COMPUTER(player)) {
            uint16_t kind = CALL(Card_Kind, card);
            if (kind == KIND_THE_FORCEFUL_SENTRY) {
                CALL(Dialog_SetText, 0x1f);
            } else if (kind == KIND_DUST_TORNADO) {
                CALL(Dialog_SetText, 0x2e);
            }
            state = GAME_VAR(uint32_t, ADDR(Question_State));
        }
        Question_Result = 0;
        Question_State = one_step_on((uint16_t)state);
        return 0;
    case 1: {
        uint16_t index;
        if (IS_COMPUTER(player)) {
            index = (uint16_t)CALL(Rand_Range, PLAYER_OF(player)->hand_count);
        } else {
            CALL(Hint_WrongTarget);
            if (Input_Pressed & INPUT_CANCEL) {
                Question_State = one_step_back(GAME_VAR(uint32_t, ADDR(Question_State)));
                return 0;
            }
            if (CALL(Pick_ClickedOn, PICK_HAND) == 0) return 0;
            index = (uint16_t)Cursor_Index;
        }
        Question_Result = index;

        uint32_t picked = PLAYER_OF(player)->hand[index].id;
        switch ((uint16_t)CALL(Card_Kind, card)) {
        case KIND_THE_FORCEFUL_SENTRY:
            break;
        case KIND_DUST_TORNADO:
            if (CALL(Card_IsMonster, picked) != 0) return 0;
            if (CALL(Card_IsUnplayable, picked) != 0) return 0;
            break;
        case KIND_MAJOR_RIOT:
            if (CALL(Card_IsMonster, picked) == 0) return 0;
            if ((uint16_t)CALL(Card_Level, picked) >= 5) return 0;
            if (CALL(Card_IsSpecialSummonOnly, picked) != 0) return 0;
            break;
        default:
            return 0;
        }
        if (!IS_COMPUTER(player) && CALL(Pick_IsConfirmed) == 0) return 0;

        CALL(Event_Post, EVENT_OF(player, EVENT_LOOK_AT_CARD), player,
             (uint8_t)Question_Result << 8 | PLACE_HAND, 0);
        return 1;
    }
    }
    return 1;
}

GAME_FN(0x5a9f50, CDECLCALL, uint32_t, Ask_ViewOpponentsDeck, (uint32_t param)) {
    uint32_t gate = ((uint32_t)Duel_Seats >> 1) & 3u;
    if (((gate >> (param & 31u)) & 1u) != 0) {
        return 1u;
    }

    uint32_t idx = (0xffffffffu - param) & 1u;
    if (*((uint8_t *)ADDR(Player_DeckCount) + idx * 0xd44u) == 0) {
        return 1u;
    }

    uint32_t state = GAME_VAR(uint32_t, ADDR(Question_State)) & 0xffffu;
    uint32_t mode = state >> 9;

    if (mode == 0) {
        CALL(Dialog_SetText, 0xf9u);

        uint32_t v = GAME_VAR(uint32_t, ADDR(Question_State));
        uint32_t w = ((v & 0xfe00u) + 0x200u) ^ (v & 0x1ffu);
        Question_State = (uint16_t)w;
        return 0u;
    }

    if (mode == 1) {
        CALL(Selection_Open, 1u - param, 2u, 0xffffffffu, 0xdu);

        uint32_t v = GAME_VAR(uint32_t, ADDR(Question_State));
        uint32_t w = ((v & 0xfe00u) + 0x200u) ^ (v & 0x1ffu);
        Question_State = (uint16_t)w;
        return 0u;
    }

    return 1u;
}

/* Painful Choice and Chosen One */
GAME_FN(0x5aa020, CDECLCALL, uint32_t, Ask_PickFromList, (uint32_t player, uint32_t card)) {
    if (IS_COMPUTER(player)) {
        uint32_t kind = (uint16_t)CALL(Card_Kind, card);
        if (kind == KIND_PAINFUL_CHOICE) {
            int32_t pick = CALL(Rand_Range, 5);
            DUEL.question.results[0] = DUEL.question.args[1 + pick];
        } else if (kind == KIND_CHOSEN_ONE) {
            int32_t pick = CALL(Rand_Range, 3);
            DUEL.question.results[0] = DUEL.question.args[1 + pick];
        }
        return 1;
    }

    uint32_t step = DUEL.question.step;
    if (step == 0) {
        CALL(Dialog_SetText, STR(0xf6, "Select one card from the list."));
    } else if (step == 1) {
        uint32_t kind = (uint16_t)CALL(Card_Kind, card);
        if (kind == KIND_PAINFUL_CHOICE) {
            kind = (uint16_t)CALL(Card_Kind, card);
            CALL(Selection_Open, player, PICK_SET_SPELL | PICK_SPELL, kind, 1);
        } else if (kind == KIND_CHOSEN_ONE) {
            kind = (uint16_t)CALL(Card_Kind, card);
            CALL(Selection_Open, player, PICK_HAND | PICK_TRAP | PICK_MONSTER, kind, 0);
        }
    } else {
        uint32_t entry = CALL(Table_GetEntry, 0);
        DUEL.question.results[0] = *(uint16_t *)entry & 0xfff;
        return 1;
    }
    DUEL.question.step++;
    return 0;
}

/* asks the player yes or no about a card; the computer answers some cards by itself */
GAME_FN(0x5bc7d0, CDECLCALL, uint32_t, Ask_YesNo, (uint32_t player, uint32_t kind, uint32_t card)) {
    uint32_t buf[64];
    uint32_t old_state = GAME_VAR(uint32_t, ADDR(Question_State));
    uint32_t step = (old_state & 0xffff) >> 9;

    if (step == 0) {
        uint8_t seats = Duel_Seats;
        uint32_t is_computer = ((((uint32_t)seats >> 1) & 3) >> (player & 0x1f)) & 1;
        if (is_computer) {
            uint32_t id = kind & 0xffff;
            if (id == KIND_KURIBOH || id == KIND_MAGIC_DRAIN || id == KIND_GILASAURUS)
                Question_Result = 1;
            else
                Question_Result = 0;
            return 1;
        }
        uint32_t new_state = ((old_state & 0xfe00) + 0x200) ^ (old_state & 0x1ff);
        Question_State = (uint16_t)new_state;
        return 0;
    }

    if (step != 1) {
        Question_Result = Dialog_Answer;
        return 1;
    }

    uint32_t id = kind & 0xffff;
    int ask = 1;

    if (id > KIND_PROHIBITION) {
        if (id == KIND_MAGIC_DRAIN) {
            CALL(Text_Copy, buf, 0xb);
        } else if (id == KIND_GILASAURUS) {
            uint32_t name = CALL(Card_FromKind, kind);
            name = CALL(Card_Name, name);
            CALL(Format_ExpandString, buf, 0xe, name);
        } else {
            uint32_t name = CALL(Card_FromKind, kind);
            name = CALL(Card_Name, name);
            CALL(Format_ExpandString, buf, 0xfa, name);
        }
    } else if (id == KIND_PROHIBITION) {
        uint32_t name = CALL(Card_Name, card);
        CALL(Format_ExpandString, buf, 0x106, name);
        ask = 0;
    } else if (id == KIND_KURIBOH) {
        uint32_t name = CALL(Card_FromKind, kind);
        name = CALL(Card_Name, name);
        CALL(Format_ExpandString, buf, 0xe3, name);
    } else if (id == KIND_MAJOR_RIOT) {
        CALL(Text_Copy, buf, 0xed);
        ask = 0;
    } else {
        uint32_t name = CALL(Card_FromKind, kind);
        name = CALL(Card_Name, name);
        CALL(Format_ExpandString, buf, 0xfa, name);
    }

    CALL(Dialog_SetText, buf);
    if (ask)
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);

    uint32_t state = GAME_VAR(uint32_t, ADDR(Question_State));
    uint32_t new_state = ((state & 0xfe00) + 0x200) ^ (state & 0x1ff);
    Question_State = (uint16_t)new_state;
    return 0;
}

/* runs one step of what a player is being asked to do; 0 if there is nothing to do yet */
GAME_FN(0x5bc9b0, CDECLCALL, uint32_t, Question_Run, (void))
{
    Question *question = &DUEL.question;
    uint32_t player = question->player;
    uint32_t arg1 = question->args[0], arg2 = question->args[1];
    uint32_t done;

    if (!question->is_open) return 0;
    if (question->over_net && player != SEATS.viewer) done = Pending_Questions >> 14 & 1;
    else switch (question->what) {
    case QUESTION_DISCARD:             done = CALL(Ask_Discard, player, arg1, arg2 & 1, arg2 & 2); break;
    case QUESTION_DISCARD_COST:        done = CALL(Ask_DiscardCost, player, arg1, arg2 & 1, arg2 & 4, arg2 & 8); break;
    case QUESTION_DISCARD_RANDOM:      done = CALL(Ask_DiscardRandom, player, arg1, arg2); break;
    case QUESTION_RANDOM_HAND_CARD:    done = CALL(Ask_RandomHandCard, player, arg1, arg2); break;
    case QUESTION_OPPONENTS_HAND_CARD: done = CALL(Ask_OpponentsHandCard, player); break;
    case QUESTION_HAND_CARD:           done = CALL(Ask_HandCard, player, arg1); break;
    case QUESTION_VIEW_OPPONENTS_DECK: done = CALL(Ask_ViewOpponentsDeck, player); break;
    case QUESTION_TRIBUTE:             done = CALL(Ask_Tribute, player, arg1, arg2); break;
    case QUESTION_MONSTER_TYPE:        done = CALL(Ask_MonsterType, player, arg1); break;
    case QUESTION_ATTRIBUTE:           done = CALL(Ask_Attribute, player, arg1); break;
    case QUESTION_PICK_FROM_LIST:      done = CALL(Ask_PickFromList, player, arg1); break;
    case QUESTION_SUMMON_FROM_GRAVE:   done = CALL(Ask_SummonFromGrave, player, arg1, arg2); break;
    case QUESTION_YES_NO:              done = CALL(Ask_YesNo, player, arg1, arg2); break;
    case QUESTION_FINISH_FIGHT:        done = CALL(Battle_FinishFight, player, arg1); break;
    default: return 0;
    }
    if (done) {
        if (question->over_net && question->player == SEATS.viewer)
            CALL(Net_Send, NET_ANSWER, &question->results[0], sizeof(question->results));
        question->is_open = 0;
    }
    return 1;
}

/* asks a player one of the questions, keeping the step and the over-the-net mark */
GAME_FN(0x5bcc70, CDECLCALL, uint32_t, Question_Ask, (uint32_t player, uint32_t what, uint32_t arg1, uint32_t arg2))
{
    Question *question = &DUEL.question;
    question->args[1] = (uint16_t)arg2;
    question->what = what;
    question->player = player;
    question->args[0] = (uint16_t)arg1;
    return CALL(Question_Start);
}

/* passes the question that just opened on to the other player's computer and waits for its answer */
GAME_FN(0x5bccc0, CDECLCALL, void, Question_Start, (void))
{
    uint32_t state = GAME_VAR(uint32_t, ADDR(Question_State)) & 0x1fc;
    uint8_t seats = Duel_Seats;
    uint8_t open_state = (uint8_t)state | 2;
    uint16_t message[9];

    Question_State = (uint16_t)((state & 0xffff) | 2);
    /* the question is for the player who is not on this screen */
    if ((((uint32_t)(uint8_t)~seats & 1) ^ (((uint32_t)open_state >> 2) & 1)) & 0xffff)
        return;
    if ((Duel_Phase & 0x10) == 0)
        return;
    state = GAME_VAR(uint32_t, ADDR(Question_State));
    if ((state & 0x1f8) == 0x18)    /* QUESTION_DISCARD_RANDOM: there is nothing to answer */
        return;
    message[0] = (uint16_t)((state >> 3) & 0x3f);
    CALL(MemCopy, (uint8_t *)message + 2, ADDR(Question_Arg), 16);    /* Question_Arg: Question_Arg */
    CALL(Net_Send, NET_QUESTION, (uint32_t)(uintptr_t)message, sizeof(message));
    uint32_t pending = Pending_Questions;
    pending &= ~0x4000u;
    GAME_VAR(uint8_t, ADDR(Question_State)) |= 1;
    Pending_Questions = pending;
}

/* asks a question whose arguments are copied from a list, at most eight of them */
GAME_FN(0x5bcd60, CDECLCALL, uint32_t, Question_AskWith, (uint32_t player, uint32_t what, const void *args, uint32_t count))
{
    Question *question = &DUEL.question;
    if ((int32_t)count > 8) count = 8;
    question->what = what;
    question->player = player;
    CALL(MemCopy, question->args, args, count * 2);
    return CALL(Question_Start);
}

GAME_FN(0x5bcdc0, CDECLCALL, uint32_t, Question_Discard, (uint32_t player, uint32_t count, uint32_t flag1, uint32_t flag2))
{
    uint32_t flags;
    if (count == 0) return 0;
    flags = 0;
    if (flag1) flags = 1;
    if (flag2) flags |= 2;
    return CALL(Question_Ask, player, QUESTION_DISCARD, count, flags);
}

/* asks which cards to discard as a cost */
GAME_FN(0x5bce00, CDECLCALL, uint32_t, Question_DiscardCost, (uint32_t player, uint32_t count, uint32_t flag1, uint32_t flag2))
{
    int32_t fragrance = (int32_t)CALL(Field_CountActiveBoth, KIND_ANTI_SPELL_FRAGRANCE);
    uint32_t flags = flag1 ? 1u : 0u;
    if (fragrance > 0) flags |= 4u;
    if (flag2) flags |= 8u;
    return CALL(Question_Ask, player, QUESTION_DISCARD_COST, count, flags | 0x10u);
}

/* adds to a discard-random question that is already running instead of asking again */
GAME_FN(0x5bce50, CDECLCALL, uint32_t, Question_DiscardRandom, (uint32_t player, uint32_t count, uint32_t amount))
{
    Question *question = &DUEL.question;
    if (question->is_open && question->player == player && question->what == QUESTION_DISCARD_RANDOM) {
        question->args[1] += (uint16_t)amount;
        return amount & 0xffff;
    }
    return CALL(Question_Ask, player, QUESTION_DISCARD_RANDOM, count, amount);
}

GAME_FN(0x5bcea0, CDECLCALL, uint32_t, Question_RandomHandCard, (uint32_t player, uint32_t value))
{
    return CALL(Question_Ask, player, QUESTION_RANDOM_HAND_CARD, 0, value);
}

GAME_FN(0x5bcec0, CDECLCALL, uint32_t, Question_OpponentsHandCard, (uint32_t player)) {
    return CALL(Question_Ask, player, QUESTION_OPPONENTS_HAND_CARD, 0, 0);
}

GAME_FN(0x5bcee0, CDECLCALL, uint32_t, Question_HandCard, (uint32_t player, uint32_t value)) {
    return CALL(Question_Ask, player, QUESTION_HAND_CARD, value, 0);
}

GAME_FN(0x5bcf00, CDECLCALL, uint32_t, Question_Tribute, (uint32_t player, uint32_t first, uint32_t second)) {
    return CALL(Question_Ask, player, QUESTION_TRIBUTE, first, second);
}

GAME_FN(0x5bcf20, CDECLCALL, uint32_t, Question_ViewOpponentsDeck, (uint32_t player)) {
    return CALL(Question_Ask, player, QUESTION_VIEW_OPPONENTS_DECK, 0, 0);
}

GAME_FN(0x5bcf40, CDECLCALL, uint32_t, Question_YesNo, (uint32_t player, uint32_t about)) {
    return CALL(Question_Ask, player, QUESTION_YES_NO, about, 0);
}

GAME_FN(0x5bcf60, CDECLCALL, uint32_t, Question_YesNoAbout, (uint32_t player, uint32_t first, uint32_t second)) {
    return CALL(Question_Ask, player, QUESTION_YES_NO, first, second);
}

/* asks which of two attributes a card should get, both packed into one word */
GAME_FN(0x5bcf80, CDECLCALL, uint32_t, Question_Attribute, (uint32_t player, uint32_t first, uint32_t second)) {
    uint32_t both = (first & 0xff) | (second & 0xff) << 8;
    return CALL(Question_Ask, player, QUESTION_ATTRIBUTE, both, 0);
}

GAME_FN(0x5bcfa0, CDECLCALL, uint32_t, Question_MonsterType, (uint32_t player, uint32_t type)) {
    return CALL(Question_Ask, player, QUESTION_MONSTER_TYPE, type, 0);
}

GAME_FN(0x5bcfc0, CDECLCALL, uint32_t, Question_SummonFromGrave, (uint32_t player, uint32_t first, uint32_t second)) {
    return CALL(Question_Ask, player, QUESTION_SUMMON_FROM_GRAVE, first, second);
}

/* asks which card to pick: the first entry comes from the caller, then count cards from the list */
GAME_FN(0x5bcfe0, CDECLCALL, uint32_t, Question_PickFromList,
        (uint32_t player, uint32_t first, uint32_t choices, int32_t count))
{
    uint16_t list[8];

    list[0] = (uint16_t)first;
    if (count > 0) {
        const uint8_t *source = (const uint8_t *)(uintptr_t)choices;
        for (int32_t i = 0; i < count; ++i) {
            list[i + 1] = (uint16_t)(source[i * 2] | (uint16_t)source[i * 2 + 1] << 8);
        }
    }
    return CALL(Question_AskWith, player, QUESTION_PICK_FROM_LIST, list, (uint32_t)count + 1u);
}

GAME_FN(0x5bd030, CDECLCALL, uint32_t, Question_FinishFight, (uint32_t value))
{
    return CALL(Question_Ask, DUEL.phase.player, QUESTION_FINISH_FIGHT, value, 0);
}
