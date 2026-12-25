/* What cards cost: life, tributes, discards */
#include "../../types/chain.h"
#include "../../types/cursor.h"
#include "../../types/events.h"

/* what using this card costs in life points */
GAME_FN(0x57c450, CDECLCALL, uint32_t, Card_LifeCost, (uint32_t player, uint32_t card)) {
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    switch (kind) {
    case KIND_MONSTER_EYE:
    case KIND_TOON_WORLD:
    case KIND_SEVEN_TOOLS_OF_THE_BANDIT:
    case KIND_CONFISCATION:
    case KIND_DELINQUENT_DUO:
    case KIND_SEAL_OF_THE_ANCIENTS:
        return 1000;
    case KIND_CYBER_STEIN:
        return 5000;
    case KIND_GALE_DOGRA:
        return 3000;
    case KIND_ULTIMATE_OFFERING:
    case KIND_INSPECTION:
        return 500;
    case KIND_PREMATURE_BURIAL:
        return 800;
    case KIND_SOLEMN_JUDGMENT:
    case KIND_DARK_MAGIC_CURTAIN:
        return CALL(Half_RoundDown, PLAYER_OF(player)->life);
    default:
        return 0;
    }
}

/* pays what using the card costs in life points */
GAME_FN(0x57c5c0, CDECLCALL, uint32_t, Cost_PayLife, (Effect *effect)) {
    uint32_t cost = CALL(Card_LifeCost, effect->player, effect->id);
    CALL(Player_PayLife, effect->player, cost);
    return 1;
}

/* marks the card's own place, so its effect can only be used once per turn */
GAME_FN(0x57c5f0, CDECLCALL, uint32_t, Cost_OncePerTurn, (Effect *effect)) {
    if ((effect->from & 0x3000) == 0x2000)
        return 1;

    uint32_t location = CALL(Card_FindLocation, (uint8_t)effect->value);

    if ((effect->from & 1) != (location & 0xff))
        return 1;
    uint32_t place = (effect->from >> 1) & 0x1f;
    if (place != ((location >> 8) & 0xff))
        return 1;

    CALL(Event_Post, effect->from << 15 | EVENT_SET_EFFECT_READY, place, 0, location >> 16);
    return 1;
}

/* asks the player for one monster to pay as a tribute */
GAME_FN(0x57c660, CDECLCALL, uint32_t, Cost_TributeOne, (Effect *effect)) {
    CALL(Question_Tribute, effect->player, 0xffff, 1);
    return 1;
}

/* asks the player for two monsters to pay as a tribute */
GAME_FN(0x57c680, CDECLCALL, uint32_t, Cost_TributeTwo, (Effect *effect)) {
    CALL(Question_Tribute, effect->player, 0xffff, 2);
    return 1;
}

/* the card itself is the tribute */
GAME_FN(0x57c6a0, CDECLCALL, uint32_t, Cost_TributeAnother, (Effect *effect)) {
    CALL(Question_Tribute, effect->player, TABLE_SPOT(effect->player, effect->place), 1);
    return 1;
}

/* The step number lives in the high byte of Ask_CostStep; the low byte is carried along unchanged. */
static uint16_t NextCostStep(uint16_t state) {
    uint32_t high = ((uint32_t)state & 0xff00) + 0x100;
    return (uint16_t)(high ^ ((uint32_t)state & 0x00ff));
}

/* The cost of Axe of Despair: one of that player's monsters is offered as tribute. */
GAME_FN(0x57c6e0, CDECLCALL, int32_t, Cost_AxeOfDespair, (Effect *effect)) {
    uint16_t flags = effect->from;
    if ((flags & 0x3000) != 0x2000)
        return 1;

    uint16_t state = Ask_CostStep;
    uint32_t phase = (uint32_t)state >> 8;

    if (phase == 1) {
        if (Dialog_Answer == 0)
            return -1;
        Ask_CostStep = NextCostStep(Ask_CostStep);
        return 0;
    }

    if (phase == 2) {
        CALL(Question_Tribute, (uint32_t)(flags & 1), 0xffff, 1);
        Ask_CostStep = NextCostStep(Ask_CostStep);
        return 0;
    }

    if (phase != 0)
        return 1;

    if (CALL(Field_CountTributes, (uint32_t)(flags & 1), 0xffffffff) == 0)
        return -1;

    int found = 0;
    uint32_t triggers = Trigger_State;

    if ((triggers & 0x7f00) != 0) {
        int32_t i = 0;
        for (;;) {
            uint8_t kind = CHAIN_STATE.trigger_kinds[i];
            uint16_t old_flags = effect->from;
            effect->from = (uint16_t)(((uint32_t)(kind & 0x3f) << 6) | ((uint32_t)old_flags & 0xf03f));

            kind = CHAIN_STATE.trigger_kinds[i];
            if (kind == TRIGGER_DESTROYED_IN_BATTLE || kind == TRIGGER_LEFT_TABLE) {
                uint32_t serial = CHAIN_STATE.trigger_places[i] & 0xff;
                uint32_t card_id = CALL(Card_IdFromSerial, serial);
                if ((uint32_t)effect->id == card_id)
                    found = 1;
            }

            triggers = Trigger_State;
            i++;
            if (!(i < (int32_t)((triggers >> 8) & 0x7f)))
                break;
        }
    }

    if (!found) {
        uint32_t seats = Duel_Seats;
        uint32_t computer = (((seats >> 1) & 3) >> (uint32_t)(effect->from & 1)) & 1;
        if ((~computer & 1) != 0)
            CALL(Dialog_SetText, 0x107);
        return -1;
    }

    uint32_t seats = Duel_Seats;
    uint32_t computer = (((seats >> 1) & 3) >> (uint32_t)(effect->from & 1)) & 1;
    if (computer == 0) {
        uint32_t name = CALL(Card_Name, (uint32_t)effect->id);
        uint8_t *buf = (uint8_t *)guest_frame() + 0xc;
        CALL(Format_ExpandString, buf, 0x17, name);
        CALL(Dialog_SetText, buf);
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
    } else {
        uint32_t count = CALL(Field_CountMonsters, (uint32_t)(effect->from & 1));
        Dialog_Answer = ((int32_t)count > 1) ? 1 : 0;
    }

    Ask_CostStep = NextCostStep(Ask_CostStep);
    return 0;
}

/* moves Ask_CostStep on to its next step, the step lives in its high byte */
static void PayForDeckTop_NextCostStep(uint32_t old_state)
{
    Ask_CostStep = (uint16_t)(((old_state & 0xff00) + 0x100) ^ (old_state & 0xff));
}

/* Horn of Light and Malevolent Nuzzler, 500 to go back on top of the deck */
GAME_FN(0x57c910, CDECLCALL, uint32_t, Cost_PayForDeckTop, (Effect *effect))
{
    uint16_t from = effect->from;
    if ((from & 0x3000) != 0x2000)      /* only an effect that comes by itself pays this */
        return 1;

    uint16_t cost_state = CHAIN_STATE.cost_step;

    switch (cost_state >> 8) {
    case 0: {
        if (PLAYER_OF(from & 1)->life <= 500)
            return 0;

        uint32_t found = 0;
        for (uint32_t i = 0; i < CHAIN_STATE.trigger_count; i++) {
            uint8_t kind = CHAIN_STATE.trigger_kinds[i];
            effect->index = kind;       /* the trigger this cost answers */
            kind = CHAIN_STATE.trigger_kinds[i];
            if ((kind == TRIGGER_DESTROYED_IN_BATTLE || kind == TRIGGER_LEFT_TABLE)
                && CALL(Card_IdFromSerial, CHAIN_STATE.trigger_places[i] & 0xff) == effect->id)
                found = 1;
        }

        if (found) {
            if (IS_COMPUTER(effect->from & 1)) {
                Dialog_Answer = 1;
            } else {
                char text[256] = {0};
                uint32_t name = CALL(Card_Name, effect->id);
                CALL(Format_ExpandString, text, 0x18, name);
                CALL(Dialog_SetText, text);
                CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
            }
            PayForDeckTop_NextCostStep(CHAIN_STATE.cost_step);
            return 0;
        }

        if (!IS_COMPUTER(effect->from & 1))
            CALL(Dialog_SetText, 0x107);
        return 0xffffffff;
    }
    case 1:
        if (Dialog_Answer == 0)
            return 0xffffffff;
        PayForDeckTop_NextCostStep(cost_state);
        return 0;
    case 2:
        CALL(Player_PayLife, from & 1, 500);
        PayForDeckTop_NextCostStep(CHAIN_STATE.cost_step);
        return 0;
    }
    return 1;
}

GAME_FN(0x57cb50, CDECLCALL, uint32_t, Cost_TributeItself, (Effect *effect))
{
    CALL(Place_Tribute, effect->player, effect->place);
    return 1;
}

/* Skull Archfiend of Lightning: asks whether to pay 500 life points for its effect */
GAME_FN(0x57cb80, CDECLCALL, uint32_t, Cost_SkullArchfiend, (Effect *effect))
{
    uint32_t state = Ask_CostStep;
    uint32_t player = effect->player;

    switch (state >> 8) {
    case 1:
        if (Dialog_Answer == 0)
            return 0xffffffff;
        CALL(Player_PayLife, player, 500);
        return 1;
    case 0:
        break;
    default:
        return 1;
    }

    if (SEATS.computer >> player & 1) {
        Dialog_Answer = 1;
    } else {
        uint32_t card = CALL(Card_FromKind, KIND_SKULL_ARCHFIEND_OF_LIGHTNING);
        uint32_t name = CALL(Card_Name, card);
        CALL(Format_ExpandString, guest_frame(), 0xe4, name);
        CALL(Dialog_SetText, guest_frame());
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        state = Ask_CostStep;
    }
    Ask_CostStep = ((state & 0xff00) + 0x100) ^ (uint8_t)Ask_CostStep;
    return 0;
}

/* only in the standby phase of its owner's turn */
GAME_FN(0x57cc80, CDECLCALL, uint32_t, Cost_JigenBakudan, (Effect *effect))
{
    uint16_t from = effect->from;
    uint8_t phase = Duel_Phase;

    if ((((uint8_t)from ^ phase) & 1) == 0 && (phase & 0xe) == 2) {
        CALL(Place_Tribute, from & 1, (from >> 1) & 0x1f);
    }
    return 1;
}

/* Flags the copy of Parasite Paracide in its owner's hand, so it can't be discarded */
GAME_FN(0x57ccc0, CDECLCALL, uint32_t, Cost_ParasiteParacide, (uint8_t *param)) {
    uint32_t flags = FIELD(uint16_t, param, 2);

    /* only the part of the effect that comes by itself */
    if ((flags & 0x3000u) == 0x2000u) {
        uint32_t player = flags & 1;
        uint32_t serial = (FIELD(uint16_t, param, 4) >> 5) & 0xff;
        int32_t found = (int32_t)CALL(Hand_FindSerial, player, serial);

        if (found >= 0) {
            uint32_t hand_index = player + (uint32_t)found + player * 0x350;
            Card *card = (Card *)(ADDR(Player_Hand) + hand_index * 4);
            uint32_t slot = CALL(Hand_IsParasite, player, card);

            if (slot != 0)
                CALL(Event_PostFlag, FIELD(uint16_t, param, 2) & 1, 0xb, slot - 1);
        }
    }
    return 1;
}

/* Asks the player on the screen whether to pay the cost; the answer arrives on the next call */
GAME_FN(0x57cd40, THISCALL, uint32_t, Cost_AskIfWanted, (uint32_t self)) {
    Effect *effect = (Effect *)(uintptr_t)ORIG_STACK(uint32_t, 0x104);

    if (effect->part != 1)
        return 1;

    uint32_t seats = ((uint32_t)Duel_Seats >> 1) & 3;
    if (((seats >> (effect->player & 1)) & 1) != 0)
        return 1;

    uint32_t step = ((uint32_t)Ask_CostStep >> 8) & 0xff;
    if (step == 0) {
        uint8_t *buf = (uint8_t *)guest_frame();
        uint32_t name = CALL(Card_Name, (self & 0xffff0000u) | effect->id);

        CALL(Format_ExpandString, buf, KIND_ENCHANTING_MERMAID, name);
        CALL(Dialog_SetText, buf);
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);

        uint32_t word = Ask_CostStep;
        Ask_CostStep = (uint16_t)((((word & 0xff00u) + 0x100u) ^ (word & 0xffu)) & 0xffffu);
        return 0;
    }
    if (step == 1)
        return Dialog_Answer != 0 ? 1 : 0xffffffff;

    return 1;
}

/* Tributes a monster on the table, or drops the mark of a card taken back from the graveyard */
GAME_FN(0x57ce10, CDECLCALL, uint32_t, Cost_TakeBackFromGrave, (Effect *effect)) {
    if (effect->part != 2) {
        CALL(Place_Tribute, effect->player, effect->place);
        return 1;
    }

    uint16_t kind = (uint16_t)CALL(Card_Kind, effect->id);
    CALL(Player_DropMark, effect->player, kind, 0);
    return 1;
}

/* Ask_TargetStep read whole: the step of the target dialog below, the count picked so far above */
#define TARGET_STATE GAME_VAR(uint16_t, ADDR(Ask_TargetStep))

/* steps the cost state machine on by one state, the state sits in the high byte of the word */
static void NextCostState(void)
{
    uint16_t word = Ask_CostStep;
    Ask_CostStep = (uint16_t)((((word >> 8) + 1) & 0xff) << 8 | (word & 0xff));
}

/* one more monster banished */
static void CountBanished(void)
{
    uint16_t word = TARGET_STATE;
    TARGET_STATE = (uint16_t)((((word >> 8) + 1) & 0xff) << 8 | (word & 0xff));
}

/* Skull Lair's cost: banish monsters from the graveyards, as many as its effect can target */
GAME_FN(0x57ce80, CDECLCALL, uint32_t, Cost_SkullLair, (Effect *effect, Effect *cause))
{
    uint32_t step = Ask_CostStep >> 8;

    if (step == 0) {
        if (effect->part == 1) {
            Dialog_Answer = 1;
        } else {
            uint32_t can = CALL(CanUse_SkullLair, effect, cause, 0);
            if (can == 2) {
                uint32_t player = effect->player;
                uint32_t computer = ((((uint32_t)Duel_Seats >> 1) & 3) >> player) & 1;
                if (computer == 0) {
                    CALL(Dialog_SetText, 0x10e);
                    CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
                } else {
                    Dialog_Answer = 1;
                }
            } else {
                Dialog_Answer = 0;
            }
        }
        NextCostState();
        return 0;
    }

    if (step == 1) {
        effect->targets[0] = Dialog_Answer;
        if (Dialog_Answer != 0) {
            NextCostState();
            return 0;
        }
        return 1;
    }

    if (CALL(Player_HasMark, effect->player, KIND_SPIRIT_ELIMINATION) == 0) {
        step = Ask_CostStep >> 8;

        switch (step) {
        case 2: {
            int32_t most;
            int32_t count;
            uint32_t player = effect->player;
            uint32_t computer = ((((uint32_t)Duel_Seats >> 1) & 3) >> player) & 1;

            if (computer == 0) {
                CALL(Dialog_SetText, 0xa4);
                NextCostState();
                return 0;
            }

            most = CALL(Grave_CountMonsters, effect->player);
            if (most <= 12) {
                most = CALL(Grave_CountMonsters, effect->player);
            } else {
                most = 12;
            }

            count = most;
            if (most > 0) {
                do {
                    effect->targets[1] = (uint16_t)count;
                    if (CALL(Effect_CountTargetsOf, effect, (uint32_t)(1 - effect->player)) != 0) {
                        break;
                    }
                    count--;
                } while (count > 0);
            }

            if (count == 0) {
                count = 1;
                if (most >= count) {
                    do {
                        effect->targets[1] = (uint16_t)count;
                        if (CALL(Effect_CountTargetsOf, effect, effect->player) != 0) {
                            break;
                        }
                        count++;
                    } while (count <= most);
                }
            }

            Dialog_Answer = (uint16_t)count;
            TARGET_STATE &= 0xff;
            Ask_CostStep = (uint16_t)((Ask_CostStep & 0xff) | 0x500);
            return 0;
        }

        case 3:
            CALL(Selection_Open, effect->player, 0x23, KIND_SKULL_LAIR, 0);
            NextCostState();
            return 0;

        case 4:
            effect->targets[1] = Dialog_Answer;
            if (CALL(Effect_CountTargets, effect) != 0) {
                TARGET_STATE &= 0xff;
                NextCostState();
            } else {
                Ask_CostStep = (uint16_t)(Ask_CostStep - 0x100);
            }
            return 0;

        case 5:
            if ((TARGET_STATE >> 8) < Dialog_Answer) {
                uint32_t player = effect->player;
                uint32_t computer = ((((uint32_t)Duel_Seats >> 1) & 3) >> player) & 1;

                if (computer != 0) {
                    uint32_t card = effect->id;
                    CALL(Cpu_PickCard, effect->player, card, 0);
                } else {
                    CALL(Selection_FindIndexByNumber, (TARGET_STATE >> 8) + 1);
                }

                uint32_t entry = CALL(Table_GetEntry, 0);
                CALL(Grave_Banish, effect->player, (uint32_t *)entry, 0);
                CountBanished();
                return 0;
            }
            return 1;

        default:
            return 1;
        }
    } else {
        step = Ask_CostStep >> 8;

        if (step == 2) {
            CALL(Dialog_SetText, 0xa4);
            TARGET_STATE &= 0xff;
            NextCostState();
            return 0;
        }

        if (step == 3) {
            uint32_t count = CALL(Field_CountMonsters, effect->player);
            if (count == 0) {
                NextCostState();
                return 0;
            }

            {
                uint32_t chosen = TARGET_STATE >> 8;
                uint32_t monsters = CALL(Field_CountMonsters, effect->player);
                uint32_t total = chosen + monsters;
                uint32_t found = 0;
                uint32_t row;

                for (row = 0; row < 2; row++) {
                    uint32_t player = row & 1;
                    uint32_t place;

                    for (place = 0; place < 5; place++) {
                        Place *monster = (Place *)(ADDR(Place_Card) + player * sizeof(Player) + place * sizeof(Place));
                        uint32_t word = monster->card.word;
                        uint32_t id = word & 0xfff;
                        uint32_t level;
                        uint32_t level2;

                        if (id == 0) {
                            continue;
                        }

                        level = CALL(Card_Level, id) & 0xffff;
                        if ((int32_t)level <= (int32_t)chosen) {
                            continue;
                        }

                        level2 = CALL(Card_Level, id) & 0xffff;
                        if ((int32_t)level2 <= (int32_t)total) {
                            found = 1;
                            break;
                        }
                    }
                }

                if (found == 0) {
                    NextCostState();
                    return 0;
                }

                if ((Input_Pressed & INPUT_CANCEL) != 0) {
                    uint32_t counter = TARGET_STATE >> 8;

                    if (counter == 0) {
                        Ask_CostStep = (uint16_t)(Ask_CostStep & 0xff);
                        return 0;
                    }

                    effect->targets[1] = (uint16_t)counter;
                    if (CALL(Effect_CountTargets, effect) != 0) {
                        NextCostState();
                    }
                    return 0;
                } else {
                    CALL(Hint_WrongTarget);
                    if (CALL(Pick_ClickedOn, PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE) == 0)
                        return 0;
                    uint32_t player = Cursor_Player & 1;
                    uint32_t zone = Cursor_Index;
                    uint32_t offset = player * sizeof(Player) + zone * sizeof(Place);
                    Place *clicked = (Place *)(ADDR(Place_Card) + offset);
                    if (clicked->card.id == 0)
                        return 0;

                    if (CALL(Pick_IsConfirmed) == 0) {
                        return 0;
                    }

                    uint32_t spot_player = Cursor_Player;
                    uint32_t spot_place = Cursor_Index;
                    CALL(Place_BanishBy, effect, spot_player, spot_place, 0);

                    CountBanished();
                    return 0;
                }
            }
        }

        if (step == 4) {
            uint32_t counter = TARGET_STATE >> 8;
            effect->targets[1] = (uint16_t)counter;
            NextCostState();
            return 0;
        }

        return 1;
    }
}

/* The computer pays 2000 life points only if that leaves it above the other player's life plus 1000. */
GAME_FN(0x57d420, CDECLCALL, int32_t, Cost_NeedleBall, (uint32_t effect)) {
    uint16_t from = *(const volatile uint16_t *)(effect + 2);
    uint32_t player = (uint32_t)from & 1u;
    uint32_t computer_flags = ((uint32_t)*(volatile uint8_t *)ADDR(Duel_Seats) >> 1) & 3u;
    if (((computer_flags >> player) & 1u) != 0) {
        uint32_t other = (~player) & 1u;
        uint32_t other_life = *(volatile uint16_t *)(ADDR(Player_LifePoints) + other * 0xd44u);
        uint32_t own_life = *(volatile uint16_t *)(ADDR(Player_LifePoints) + player * 0xd44u);
        if (own_life <= other_life + 1000u) {
            return -1;
        }
        return 1;
    }
    uint32_t state = (*(volatile uint32_t *)ADDR(Ask_CostStep) & 0xffffu) >> 8;
    if (state == 0) {
        CALL(Dialog_SetText, 0x1d);
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        uint32_t step = *(volatile uint32_t *)ADDR(Ask_CostStep);
        uint32_t bumped = (step & 0xff00u) + 0x100u;
        uint32_t low = step & 0xffu;
        *(volatile uint16_t *)ADDR(Ask_CostStep) = (uint16_t)(bumped ^ low);
        return 0;
    }
    if (state == 1) {
        if (*(volatile uint16_t *)ADDR(Dialog_Answer) != 0) {
            CALL(Player_PayLife, player, 2000);
            return 1;
        }
        return -1;
    }
    return 0;
}

/* The effect's card must still lie on the table, face up. */
GAME_FN(0x57d510, CDECLCALL, int32_t, Cost_MutantMindmaster, (Effect *effect)) {
    Place *place = PLACE_OF(effect->player, effect->place);
    if (place->card.id == 0) return -1;
    return place->face_up ? 1 : -1;
}

/* Tributes one of the effect's target monsters: the computer picks one itself, the player clicks one. */
GAME_FN(0x57d560, CDECLCALL, uint32_t, Cost_CrushCard, (Effect *effect)) {
    uint32_t seats = *(volatile uint8_t *)&Duel_Seats;
    uint32_t player = FIELD(volatile uint8_t, effect, 2) & 1;
    if (((seats >> 1) >> player) & 1) {
        for (uint32_t other = 0; other < 2; other++) {
            uint32_t target = (FIELD(volatile uint8_t, effect, 2) & 1) ^ other;
            for (uint32_t place = 0; place < 5; place++) {
                if (CALL(Effect_IsTarget, effect, target, place)) {
                    CALL(Place_Tribute, target, place);
                    return 1;
                }
            }
        }
        return 0;
    }

    uint32_t raw = *(volatile uint32_t *)&Ask_CostStep;
    uint32_t step = (raw & 0xffff) >> 8;
    if (step == 0) {
        CALL(Dialog_SetText, 0x11);
        raw = *(volatile uint32_t *)&Ask_CostStep;
        uint32_t high = (raw & 0xff00) + 0x100;
        uint32_t low = raw & 0xff;
        Ask_CostStep = (uint16_t)(high ^ low);
        return 0;
    }
    if (step == 1) {
        if (CALL(Pick_ClickedOn, 0xf000f0)) {
            uint32_t place = *(volatile uint32_t *)&Cursor_Place;
            uint32_t index = *(volatile uint32_t *)&Cursor_Index;
            uint32_t owner = *(volatile uint32_t *)&Cursor_Player;
            uint32_t spot = index + place;
            if (CALL(Effect_IsTarget, effect, owner, spot)) {
                if (CALL(Pick_IsConfirmed)) {
                    CALL(Place_Tribute, owner, spot);
                    return 1;
                }
            }
        }
        if ((*(volatile uint32_t *)&Input_Pressed & INPUT_CANCEL) != 0) {
            raw = *(volatile uint32_t *)&Ask_CostStep;
            uint32_t low = ~raw & 0xff;
            uint32_t high = (raw & 0xff00) - 1;
            Ask_CostStep = (uint16_t)(low ^ high);
        }
    }
    return 0;
}

/* Ultimate Offering: ask whether to use the effect now, then pay the life points for it */
GAME_FN(0x57d6a0, CDECLCALL, uint32_t, Cost_UltimateOffering, (Effect *effect, uint32_t unused)) {
    uint32_t step = Ask_CostStep >> 8;

    if (step == 0) {
        if (effect->part != 0) {
            Dialog_Answer = 1;
        } else if (CALL(CanUse_UltimateOffering, effect, unused, 0) != 2) {
            Dialog_Answer = 0;
        } else {
            uint8_t seats = Duel_Seats;
            if (((seats >> 1) & 3) >> (effect->player & 31) & 1) {
                Dialog_Answer = 0;
            } else {
                CALL(Dialog_SetText, STR(0x10e, "Use the effect now?"));
                CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
            }
        }
        Ask_CostStep = (uint16_t)(((Ask_CostStep & 0xff00) + 0x100) ^ (Ask_CostStep & 0xff));
        return 0;
    }

    if (step == 1) {
        uint16_t answer = Dialog_Answer;
        effect->targets[0] = answer;
        if (answer != 0) {
            CALL(Cost_PayLife, effect, unused);
        }
        return 1;
    }

    return 1;
}

/* Only some cards discard as a cost, and they ask for different numbers of cards */
GAME_FN(0x57d7c0, CDECLCALL, uint32_t, Cost_Discard, (Effect *effect)) {
    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
    if ((uint32_t)(kind - 0x3ff) > 0x31) {
        return 1;
    }
    uint32_t count;
    switch (kind) {
    case KIND_TRIBUTE_TO_THE_DOOMED:
    case KIND_MAGIC_JAMMER:
        count = 1;
        break;
    case KIND_FINAL_DESTINY:
        count = 5;
        break;
    case KIND_DARKNESS_APPROACHES:
        count = 2;
        break;
    default:
        return 1;
    }
    CALL(Question_DiscardCost, (uint32_t)(FIELD(uint8_t, effect, 2) & 1), count, 0, 0);
    return 1;
}

/* Horn of Heaven's cost is a tribute */
GAME_FN(0x57d870, CDECLCALL, uint32_t, Cost_HornOfHeaven, (Effect *effect)) {
    uint16_t target = (uint16_t)effect->value;
    CALL(Question_Tribute, effect->player, TABLE_SPOT(target >> 8 & 1, target >> 9 & 0xf), 1);
    return 1;
}

/* Inspection's lasting effect costs life points */
GAME_FN(0x57d8b0, CDECLCALL, uint32_t, Cost_Inspection, (Effect *effect)) {
    if (effect->part == 1) {
        uint32_t cost = CALL(Card_LifeCost, effect->player, effect->id);
        CALL(Player_PayLife, effect->player, cost);
    }
    return 1;
}

/* Multiply's cost is a tribute: the computer picks one by itself, a player picks a monster on the table */
GAME_FN(0x57d8f0, CDECLCALL, uint32_t, Cost_Multiply, (Effect *effect)) {
    uint32_t step = Ask_CostStep >> 8;

    if (step == 0) {
        uint32_t computer = ((uint32_t)Duel_Seats >> 1) & 3;
        uint32_t side = ((uint32_t)FIELD(volatile uint8_t, effect, 2)) & 1;

        if ((computer >> (side & 31)) & 1) {
            for (uint32_t round = 0; round < 2; round++) {
                uint32_t player = (((uint32_t)FIELD(volatile uint8_t, effect, 2)) & 1) ^ (round == 0 ? 1u : 0u);
                for (uint32_t place = 0; place <= 4; place++) {
                    if (CALL(Effect_IsTarget, effect, player, place) != 0) {
                        CALL(Place_Tribute, player, place);
                        return 1;
                    }
                }
            }
            return 1;
        }

        uint8_t text[0x200] = {0};
        uint32_t card = CALL(Card_FromKind, KIND_KURIBOH);
        uint32_t name = CALL(Card_Name, card);
        CALL(Format_ExpandString, text, 0x13, name);
        CALL(Dialog_SetText, text);

        uint16_t old = Ask_CostStep;
        Ask_CostStep = (uint16_t)(((old & 0xff00u) + 0x100u) ^ (old & 0xffu));
        return 0;
    }

    if (step == 1) {
        if (CALL(Pick_ClickedOn, 0xe000e0) != 0) {
            uint32_t player = Cursor_Player;
            uint32_t spot = Cursor_Index + Cursor_Place;
            if (CALL(Effect_IsTarget, effect, player, spot) != 0) {
                if (CALL(Pick_IsConfirmed) != 0) {
                    CALL(Place_Tribute, player, spot);
                    return 1;
                }
            }
        }
        return 0;
    }

    return 0;
}

/* Magic Crusher's cost: ask whether to use the effect, then which Spell Card to discard */
GAME_FN(0x57da50, CDECLCALL, uint32_t, Cost_TypeZeroMagicCrusher, (Effect *effect, uint32_t cause)) {
    uint32_t step = ((uint32_t)GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep)) >> 8) & 0xff;

    if (step == 0) {
        if ((effect->from & 0x3000) == 0x1000) {
            GAME_VAR(volatile uint16_t, ADDR(Dialog_Answer)) = 1;
        } else if (CALL(CanUse_TypeZeroMagicCrusher, effect, cause, 0) == 2
                   && !((((uint32_t)GAME_VAR(volatile uint8_t, ADDR(Duel_Seats)) >> 1 & 3) >> effect->player) & 1)) {
            CALL(Dialog_SetText, 0x10e);     /* "Use the effect now?" */
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        } else {
            GAME_VAR(volatile uint16_t, ADDR(Dialog_Answer)) = 0;
        }
        uint32_t word = GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep));
        uint32_t next = ((word & 0xff00) + 0x100) ^ (word & 0xff);
        GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep)) = (uint16_t)next;
        return 0;
    }

    if (step == 1) {
        uint16_t answer = GAME_VAR(volatile uint16_t, ADDR(Dialog_Answer));
        effect->targets[0] = answer;
        if (GAME_VAR(volatile uint16_t, ADDR(Dialog_Answer)) == 0)
            return 1;
        CALL(Dialog_SetText, 0x14);      /* pick a Spell Card to discard */
        uint32_t word = GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep));
        uint32_t next = ((word & 0xff00) + 0x100) ^ (word & 0xff);
        GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep)) = (uint16_t)next;
        return 0;
    }

    if (step == 2) {
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, PICK_HAND) != 0) {
            uint32_t player = GAME_VAR(volatile uint32_t, ADDR(Cursor_Player));
            uint32_t index = GAME_VAR(volatile uint32_t, ADDR(Cursor_Index));
            uint32_t slot = index + 849 * (player & 1);     /* the hands of the two players lie 849 words apart */
            uint16_t card_word = FIELD(volatile uint16_t, (void *)ADDR(Player_Hand), 4 * slot);
            uint32_t card_type = CALL(Card_Type, card_word & 0xfff);
            if ((uint16_t)card_type == TYPE_SPELL && CALL(Pick_IsConfirmed) != 0) {
                CALL(Hand_Use, player, index);
                return 1;
            }
        }
        if ((GAME_VAR(volatile uint32_t, ADDR(Input_Pressed)) & INPUT_CANCEL) != 0) {
            uint32_t word = GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep));
            uint32_t next = (~word & 0xff) ^ ((word & 0xff00) - 1);
            GAME_VAR(volatile uint16_t, ADDR(Ask_CostStep)) = (uint16_t)next;
        }
        return 0;
    }

    return 0;
}

/* Monster Reincarnation: discarding a card is the cost, in every phase but the end phase */
GAME_FN(0x57dc10, CDECLCALL, uint32_t, Cost_MonsterReincarnation, (Effect *effect)) {
    if (DUEL.phase.phase != PHASE_END)
        CALL(Question_DiscardCost, effect->player, 1, 1, 0);
    return 1;
}

/* Revival Jam's cost: pay 1000 life points to bring it back from the graveyard */
GAME_FN(0x57dc40, CDECLCALL, uint32_t, Cost_RevivalJam, (Effect *effect))
{
    if (effect->index != 0x15)
        return 1;

    uint32_t step = Ask_CostStep >> 8;

    if (step == 0) {
        uint32_t player = effect->player;
        if (PLAYER_OF(player)->life <= 1000)
            return 0xffffffff;
        if (IS_COMPUTER(player)) {
            Dialog_Answer = 1;
        } else {
            char text[256];
            uint32_t name = CALL(Card_Name, effect->id);
            CALL(Format_ExpandString, text, 0x48, name);
            CALL(Dialog_SetText, text);
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        }
    } else if (step == 1) {
        if (Dialog_Answer != 0) {
            CALL(Player_PayLife, effect->player, 1000);
            uint16_t from = FIELD(uint16_t, effect, 2);
            uint32_t turns = ((~from ^ Duel_Phase) & 1) + 1;
            uint32_t value = (FIELD(uint16_t, effect, 4) >> 5 & 0xff) << 8 | (turns << 4 | LINK_MARK);
            CALL(Player_AddMark, from & 1, effect->id, value);
        }
    } else {
        return 0xffffffff;
    }

    Ask_CostStep = Ask_CostStep + 0x100;
    return 0;
}

/* Lady Assailant of Flames: the cost is the top three cards of the deck */
GAME_FN(0x57ddd0, CDECLCALL, uint32_t, Cost_LadyAssailant, (Effect *effect)) {
    CALL(Deck_BanishTop, effect->player, 3);
    return 1;
}

/* Fire Sorcerer: the cost is two cards of the hand, picked at random */
GAME_FN(0x57ddf0, CDECLCALL, uint32_t, Cost_FireSorcerer, (Effect *effect)) {
    CALL(Question_RandomHandCard, effect->player, 2);
    return 1;
}

/* Vanity's Fiend: its player discards a card at random */
GAME_FN(0x57de10, CDECLCALL, uint32_t, Cost_VanitysFiend, (Effect *effect)) {
    CALL(Question_DiscardRandom, effect->player, 0, 1);
    return 1;
}

/* Bazoo the Soul-Eater's cost: its player banishes cards from the graveyard, or, while Spirit
 * Elimination's mark is on him, monsters from his own field */
GAME_FN(0x57de30, CDECLCALL, uint32_t, Cost_Bazoo, (Effect *effect)) {
    uint32_t marked;
    uint32_t cost_word;
    uint32_t state;
    uint32_t grave;

    marked = CALL(Player_HasMark, effect->player, KIND_SPIRIT_ELIMINATION);
    cost_word = GAME_VAR(uint32_t, ADDR(Ask_CostStep));
    if (((cost_word & 0xffffu) >> 8) == 0) {
        uint32_t ready = (cost_word & 0xffff0000u) | (uint32_t)effect->from;
        uint32_t place_bits = ((uint32_t)(effect->from & 0xffu) >> 1) & 0x1fu;
        CALL(Event_Post, (ready << 15) | EVENT_SET_EFFECT_READY, place_bits, 0, 0);
        effect->targets[0] = 0;     /* how many cards were banished so far */
        grave = CALL(Player_CanBanishGrave, effect->player);
        if (grave == 0) return 0xffffffffu;
        if (marked == 0) {
            uint32_t kind = CALL(Card_Kind, (grave & 0xffff0000u) | (uint32_t)effect->id);
            if (CALL(Selection_Build, effect->player, kind, 0) == 0) return 0xffffffffu;
            goto pick_from_list;
        }
        goto pick_from_field;
    }
    if (marked == 0) goto pick_from_list;

pick_from_field:
    state = (GAME_VAR(uint32_t, ADDR(Ask_CostStep)) & 0xffffu) >> 8;
    if (state == 0) {
        uint32_t kind = CALL(Card_FromKind, KIND_SPIRIT_ELIMINATION);
        CALL(Event_ShowCard, effect->player, kind);
        CALL(Dialog_SetText, 0x50);     /* "Select a monster to remove from your field." */
        goto advance_step;
    }
    if (state == 1) {
        if (CALL(Field_CountMonsters, effect->player) == 0) return 1;
        if ((Input_Pressed & INPUT_CANCEL) != 0 && effect->targets[0] != 0) return 1;
        CALL(Hint_WrongTarget);
        if (CALL(Pick_ClickedOn, PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE) == 0)
            return 0;
        Place *place = PLACE_OF(Cursor_Player, Cursor_Index);
        if (place->card.id == 0) return 0;
        if (CALL(Pick_IsConfirmed) == 0) return 0;
        CALL(Place_BanishBy, effect, Cursor_Player, Cursor_Index, 0);
        effect->targets[0] += 1;
        if (effect->targets[0] != 3) return 0;
        return 1;
    }
    return 1;

pick_from_list:
    state = (GAME_VAR(uint32_t, ADDR(Ask_CostStep)) & 0xffffu) >> 8;
    if (state == 0) {
        /* "Select a card from the list that you wish to remove from the @2Graveyard@0." */
        CALL(Dialog_SetText, 0x56);
        goto advance_step;
    }
    if (state == 1) {
        uint32_t kind = CALL(Card_Kind, (uint32_t)effect->id);
        kind &= 0xffffu;
        CALL(Selection_Open, effect->player, 0x1a, kind, 0);
        goto advance_step;
    }
    if (state == 2) {
        uint16_t picked = Dialog_Answer;
        if (picked != 0) {
            uint32_t number = 0;
            do {
                uint32_t entry;
                number = number + 1;
                entry = CALL(Selection_GetEntryByNumber, number);
                CALL(Grave_Banish, effect->player, entry, 0);
                picked = Dialog_Answer;
                if (!((int32_t)number < (int32_t)(uint32_t)picked)) break;
            } while (1);
        }
        effect->targets[0] = picked;
        goto advance_step;
    }
    return 1;

advance_step:
    {
        uint32_t word = GAME_VAR(uint32_t, ADDR(Ask_CostStep));
        uint32_t next = (((word & 0xff00u) + 0x100u) ^ (word & 0xffu)) & 0xffffu;
        Ask_CostStep = (uint16_t)next;
    }
    return 0;
}
