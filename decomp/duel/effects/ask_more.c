/* Asking for several targets, graveyard cards, types */
#include "../../cards.h"
#include "../../types/cursor.h"

/* Asks for the monster that was just summoned. */
GAME_FN(0x594a10, CDECLCALL, uint32_t, Ask_SummonedMonster, (Effect *effect, uint32_t link))
{
    if (COMPUTER(effect->player)) {
        if (!CALL(Cpu_AskTarget, effect, link, 0)) return 0;
    } else if (ASKED) {
        if (!CALL(Ask_PickTarget, effect, link)) return 0;
    } else {
        effect->target_count = 0;
        if ((int)CALL(Effect_CountTargets, effect) > 1) {
            SHOW(0x10f);
            ASK_STEP(ASKED + 1);
            return 0;
        }
        uint8_t spot = FIELD(uint8_t, effect, 0x11);
        CALL(Effect_AddTarget, effect, spot & 1, spot >> 1 & 0xf);
        spot = FIELD(uint8_t, effect, 0x11);
        CALL(Effect_PushTarget, effect, ID(PLACE(spot, spot >> 1 & 0xf)));
        return 1;
    }
    uint32_t target = CALL(Effect_GetTarget, effect, 0);
    CALL(Effect_PushTarget, effect, ID(PLACE(target, target >> 8 & 0xff)));
    return 1;
}

/* the computer takes a random one of the opponent's */
GAME_FN(0x594b70, CDECLCALL, uint32_t, Ask_AnyTarget, (Effect *effect, uint32_t target)) {
    if (IS_COMPUTER(effect->player)) {
        return CALL(Cpu_AskTarget, effect, target, 0);
    }
    return CALL(Ask_PickTarget, effect, target);
}

GAME_FN(0x594bb0, CDECLCALL, uint32_t, Ask_RemoveTrap, (Effect *effect, uint32_t target)) {
    if (IS_COMPUTER(effect->player)) {
        return CALL(Cpu_AskTarget, effect, target, 0x3ec);
    }
    return CALL(Ask_PickTarget, effect, target);
}

/* Lets the player pick two of their monsters and one of the opponent's, or the computer picks them. */
static void IncrementTargetStep(void) {
    uint32_t value = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (value & 0xffffff00) | ((value + 1) & 0xff);
}

static void DecrementTargetStep(void) {
    uint32_t value = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (value & 0xffffff00) | ((value - 1) & 0xff);
}

GAME_FN(0x594c00, CDECLCALL, uint32_t, Ask_TwoProngedAttack, (Effect *effect)) {
    uint32_t seats = Duel_Seats;
    uint32_t computer = ((seats >> 1) & 3) >> effect->player;

    if ((computer & 1) == 0) {
        switch (GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) & 0xff) {
        case 0:
            CALL(Dialog_SetText, 0x82);
            effect->target_count = 0;
            IncrementTargetStep();
            return 0;
        case 1:
            if ((Input_Pressed & 0x102) != 0) {
                DecrementTargetStep();
                return 0;
            }
            CALL(Hint_WrongTarget);
            if (CALL(Pick_ClickedOn,
                     PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE) == 0) return 0;
            {
                uint32_t cursor_player = Cursor_Player;
                uint32_t cursor_place = Cursor_Index + Cursor_Place;
                if (CALL(Effect_IsTarget, effect, cursor_player, cursor_place) == 0) return 0;
                if (CALL(Ask_ConfirmTarget, effect, cursor_player, cursor_place) == 0) return 0;
            }
            IncrementTargetStep();
            return 0;
        case 2:
            CALL(Dialog_SetText, 0x83);
            IncrementTargetStep();
            return 0;
        case 3:
            if ((Input_Pressed & 0x102) != 0) {
                DecrementTargetStep();
                return 0;
            }
            CALL(Hint_WrongTarget);
            if (CALL(Pick_ClickedOn,
                     PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE) == 0) return 0;
            {
                uint32_t cursor_player = Cursor_Player;
                uint32_t cursor_place = Cursor_Index + Cursor_Place;
                uint32_t target = CALL(Effect_GetTarget, effect, 0);
                if (target == TABLE_SPOT(cursor_player & 0xff, cursor_place & 0xff)) return 0;
                if (CALL(Effect_IsTarget, effect, cursor_player, cursor_place) == 0) return 0;
                if (CALL(Ask_ConfirmTarget, effect, cursor_player, cursor_place) == 0) return 0;
            }
            IncrementTargetStep();
            return 0;
        case 4:
            CALL(Dialog_SetText, 0x84);
            IncrementTargetStep();
            return 0;
        case 5:
            if ((Input_Pressed & 0x102) == 0) {
                CALL(Hint_WrongTarget);
                if (CALL(Pick_ClickedOn,
                         (PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE) << 16) != 0) {
                    uint32_t cursor_player = Cursor_Player;
                    uint32_t cursor_place = Cursor_Index + Cursor_Place;
                    if (CALL(Effect_IsTarget, effect, cursor_player, cursor_place) != 0) {
                        if (CALL(Ask_ConfirmTarget, effect, cursor_player, cursor_place) != 0) return 1;
                    }
                }
                return 0;
            }
            DecrementTargetStep();
            return 0;
        default:
            return 1;
        }
    }

    effect->target_count = 0;

    int32_t target = (int32_t)CALL(Cpu_PickTarget, effect, effect->player, -1, -1, -1);
    if (target < 0) return 1;
    if (CALL(Ask_ConfirmTarget, effect, effect->player, target) == 0) return 1;

    target = (int32_t)CALL(Cpu_PickTarget, effect, effect->player, -1, -1, target);
    if (target < 0) return 1;
    if (CALL(Ask_ConfirmTarget, effect, effect->player, target) == 0) return 1;

    target = (int32_t)CALL(Cpu_PickTarget, effect, 1 - effect->player, 1, 0, -1);
    if (target < 0) return 1;
    CALL(Ask_ConfirmTarget, effect, 1 - effect->player, target);
    return 1;
}

GAME_FN(0x594f00, CDECLCALL, uint32_t, Ask_BanishFromGrave, (Effect *effect))
{
    uint32_t pays = CALL(Player_HasMark, OWNER(effect), KIND_SPIRIT_ELIMINATION);
    uint32_t most = 0;
    switch (KIND(EFFECT_ID(effect))) {
    case KIND_GRAVEDIGGER_GHOUL:
    case KIND_KYCOO_THE_GHOST_DESTROYER:
        most = 2;
        break;
    case KIND_SOUL_RELEASE:
        most = 5;
        break;
    }
    switch (ASKED) {
    case 0:
        effect->target_count = 0;
        if (!CALL(Player_CanBanishGrave, OWNER(effect))) return 1;
        if (pays && !CALL(Field_CountMonsters, OWNER(effect))) return 1;
        if (!pays) {
            uint32_t kind = KIND(EFFECT_ID(effect));
            if (!CALL(Selection_Build, OWNER(effect), kind, 0)) return 1;
        }
        if (KIND(EFFECT_ID(effect)) != KIND_KYCOO_THE_GHOST_DESTROYER) {
            ANSWER = 1;
        } else if (COMPUTER(OWNER(effect))) {
            ANSWER = !pays;
        } else {
            SHOW(0x4f);
            YES_OR_NO(1, 0);
        }
        break;
    case 1:
        if (!ANSWER) return 1;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) &= 0xff;
        if (pays) {
            uint32_t id = CALL(Card_FromKind, KIND_SPIRIT_ELIMINATION);
            CALL(Event_ShowCard, OWNER(effect), id);
            SHOW(0x50);
            ASK_STEP(10);
            return 0;
        }
        if (!COMPUTER(OWNER(effect))) SHOW(0x56);
        break;
    case 2: {
        uint32_t kind = KIND(EFFECT_ID(effect));
        CALL(Selection_Open, OWNER(effect), 0x17 + most, kind, 0);
        break;
    }
    case 3:
        if (!ANSWER) return 1;
        for (int n = 1;; n++) {
            uint32_t *picked = (uint32_t *)CALL(Selection_GetEntryByNumber, n);
            uint32_t serial = SERIAL(*picked);
            uint32_t kind = KIND(ID(picked));
            send_message((*picked >> 12 & 1) << 15 | 0xdf, kind, serial, 0);
            send_message(EFFECT_ID(effect) ? 0x8008 : 8, *picked >> 12 & 1, PLACE_GRAVE, 0);
            CALL(Effect_PushTarget, effect, SERIAL(*picked));
            if (n >= ANSWER) return 1;
        }
    case 10:
        if ((int)CALL(Field_CountMonsters, OWNER(effect)) <= effect->target_count) return 1;
        if (CANCELLED && (GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) & 0xff00 ||
                          KIND(EFFECT_ID(effect)) == KIND_KYCOO_THE_GHOST_DESTROYER)) return 1;
        CALL(Hint_WrongTarget);
        if (!CALL(Pick_ClickedOn, PICK_SET_MONSTER | PICK_MONSTER | PICK_IN_ATTACK | PICK_IN_DEFENSE)) return 0;
        if (!ID(PLACE(Cursor_Player, Cursor_Index))) return 0;
        if (CALL(Effect_HasTarget, effect, Cursor_Player, Cursor_Index)) return 0;
        if (!CALL(Ask_ConfirmTarget, effect, Cursor_Player, Cursor_Index)) return 0;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) += 0x100;
        return GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) >> 8 == most;
    default:
        return 1;
    }
    ASK_STEP(ASKED + 1);
    return 0;
}

GAME_FN(0x5952c0, CDECLCALL, uint32_t, Ask_TargetStats, (Effect *effect, uint32_t value))
{
    if (IS_COMPUTER(effect->player)) return CALL(Cpu_AskTarget, effect, value, 0x3f7);
    return CALL(Ask_PickTarget, effect, value);
}

GAME_FN(0x595310, CDECLCALL, uint32_t, Ask_EnemyController, (Effect *effect, uint32_t value))
{
    if (IS_COMPUTER(effect->player)) return CALL(Cpu_AskTarget, effect, value, 0x413);
    return CALL(Ask_PickTarget, effect, value);
}

/* target picking for Fairy's Hand Mirror and Shift: choose a monster on either side of the table */
GAME_FN(0x595360, CDECLCALL, uint32_t, Ask_FairysHandMirror, (Effect *effect, Effect *cause)) {
    if (Ask_TargetStep == 0) {
        effect->target_count = 0;
        uint32_t computer = ((((uint32_t)Duel_Seats >> 1) & 3) >> (effect->player & 1)) & 1;
        if (!computer) {
            uint32_t buf = (uint32_t)((uint8_t *)guest_frame() + 0x14);
            uint32_t name = CALL(Card_Name, (uint32_t)cause->id);
            CALL(Format_ExpandString, buf, 0x8a, name);
            CALL(Dialog_SetText, buf);
        }
        uint32_t step = Ask_TargetStep;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)(((step + 1) & 0xff) ^ step);
        return 0;
    }

    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;
    uint32_t pick;
    if (kind == KIND_FAIRYS_HAND_MIRROR) {
        pick = 0xf000f0;
    } else if (kind == KIND_SHIFT) {
        pick = 0xf0;
    } else {
        pick = ORIG_STACK(uint32_t, 0x10);
    }

    uint32_t computer = ((((uint32_t)Duel_Seats >> 1) & 3) >> (effect->player & 1)) & 1;
    if (computer != 0) {
        for (uint32_t side = 0; side < 2; side++) {
            uint32_t player = effect->player ^ side;
            for (uint32_t place = 0; place < 5; place++) {
                if (CALL(Effect_CanRetarget, cause, player, place) != 0) {
                    CALL(Effect_AddTarget, effect, player, place);
                    return 1;
                }
            }
            if ((CALL(Card_Kind, effect->id) & 0xffff) == KIND_SHIFT) {
                return 1;
            }
        }
        return 1;
    }

    CALL(Hint_WrongTarget);
    if (CALL(Pick_ClickedOn, pick) != 0) {
        uint32_t place = Cursor_Place;
        uint32_t index = Cursor_Index;
        uint32_t player = Cursor_Player;
        uint32_t spot = index + place;
        if (CALL(Effect_CanRetarget, cause, player, spot) != 0) {
            if (CALL(Ask_ConfirmTarget, effect, player, spot) != 0) {
                return 1;
            }
        }
    }
    if (Input_Pressed & INPUT_CANCEL) {
        uint32_t step = Ask_TargetStep;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)(((step - 1) & 0xff) ^ step);
    }
    return 0;
}

/* the question for Shift, in steps: it ends in Ask_FairysHandMirror or Ask_NewAttackTarget */
GAME_FN(0x595530, CDECLCALL, uint32_t, Ask_Shift, (Effect *effect, Effect *cause)) {
    uint8_t step = Ask_TargetStep;

    if (step == 0x0a) {
        if (IS_COMPUTER(effect->player)) {
            Dialog_Answer = 2;
        } else {
            CALL(Dialog_SetText, 0x109);        /* "Change the target of attack?" */
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
            step = Ask_TargetStep;              /* the dialog calls may have moved it */
        }
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint8_t)((step + 1) ^ step);
        return 0;
    }

    if (step == 0) {
        uint32_t result = CALL(CanUse_Shift, effect, cause, 0);
        uint32_t can_switch = 0;
        if (effect->index == 0x12) {
            uint32_t player = effect->player;
            uint32_t value = effect->value;
            if ((uint8_t)value != player && (uint8_t)(value >> 16) == player &&
                CALL(Effect_CountTargets, effect) != 0)
                can_switch = 1;
        }
        if (result == 2 && can_switch) {
            uint16_t word = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
            GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) = (word & 0xff0a) | 0x0a;
            return 0;
        }
        effect->targets[1] = (result == 2) ? 1 : 2;
    } else if (step == 0x0b) {
        effect->targets[1] = Dialog_Answer + 1;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) &= 0xff00;
    }

    uint16_t next_ask = effect->targets[1];
    if (next_ask == 1)
        return CALL(Ask_FairysHandMirror, effect, cause);
    if (next_ask == 2)
        return CALL(Ask_NewAttackTarget, effect, cause);
    return 1;
}

/* where Tailor of the Fickle may move the equip */
GAME_FN(0x595690, CDECLCALL, uint32_t, Target_NewEquipHolder, (Effect *effect, Effect *cause, uint32_t target_spot)) {
    uint32_t target_player = target_spot & 0xff;
    uint32_t target_place = target_spot >> 8 & 0xff;

    uint32_t equipped_player = CALL(Effect_GetTarget, effect, 0) & 0xff;
    uint32_t equipped_place = CALL(Effect_GetTarget, effect, 0) >> 8 & 0xff;
    uint32_t attached = CALL(Place_AttachedTo, equipped_player, equipped_place) & 0xffff;

    if (CALL(Place_CanBeTargeted, target_player, target_place) == 0) {
        return 0;
    }

    if (PLACE_OF(equipped_player, equipped_place)->in_use && attached == 0xffff) {
        uint32_t other = CALL(Effect_GetTarget, cause, 0);
        uint32_t target = target_place << 8 | target_player;
        if (other == target) {
            return 0;
        }
        if (CALL(Place_EquipFits, equipped_player, equipped_place, target_player, target_place) != 0) {
            return 1;
        }
        return 0;
    } else {
        uint32_t target = target_place << 8 | target_player;
        if (attached == target) {
            return 0;
        }
        if (CALL(Place_EquipFits, equipped_player, equipped_place, target_player, target_place) != 0) {
            return 1;
        }
        return 0;
    }
}

/* IS_COMPUTER with all four bytes read */
static inline int Tailor_IsComputer(uint32_t player) {
    return (((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3) >> player & 1) != 0;
}

/* the low byte of the word is the step, the bytes above it stay */
static inline void TailorAsk_NextStep(void) {
    uint32_t word = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = word ^ (uint8_t)((word + 1) ^ word);
}

/* Asks which equip card to move and which monster to attach it to, for Tailor of the Fickle. */
GAME_FN(0x595780, CDECLCALL, uint32_t, Ask_TailorOfTheFickle, (Effect *effect, Effect *cause))
{
    switch (GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) & 0xff) {
    case 0:
        effect->flags &= 0x1fff;    /* target_count = 0 */
        if (CALL(Effect_CountTargets, effect) == 0)
            return 0;
        if (!Tailor_IsComputer(effect->player)) {
            /* "Designate the Equip Card that you wish to switch over." */
            CALL(Dialog_SetText, 0x8b);
        } else {
            if (CALL(Cpu_AskTarget, effect, cause, 0) != 0) {
                GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) =
                    (GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) & 0xffffff00) | 2;
                return 0;
            }
        }
        break;

    case 1: {   /* the player picks the equip card */
        CALL(Hint_WrongTarget);
        uint32_t clicked = CALL(Pick_ClickedOn, 0xff00ff);
        uint32_t player = Cursor_Player;
        if (clicked == 0)
            return 0;
        uint32_t place = Cursor_Index + Cursor_Place;
        if (CALL(Target_TailorOfTheFickle, effect, (uint8_t)Cursor_Player | (place & 0xff) << 8) == 0)
            return 0;
        if (CALL(Ask_ConfirmTarget, effect, player, place) == 0)
            return 0;
        break;
    }

    case 2:
        uint32_t holders = 0;
        for (uint32_t side = 0; (int32_t)side < 2; side++) {
            uint32_t who = (uint8_t)side;
            for (uint32_t at = 0; (int32_t)at < 5; at++) {
                if (CALL(Target_NewEquipHolder, effect, cause, (at & 0xff) << 8 | who) != 0)
                    holders++;
            }
        }
        if (holders == 0)
            return 1;

        if (Tailor_IsComputer(effect->player)) {
            /* the other side of the equip card first, then its own */
            uint32_t side = CALL(Effect_GetTarget, effect, 0) & 0xff;
            uint32_t equipped = CALL(Effect_GetTarget, effect, 0);
            CALL(Place_AttachedTo, side, (uint8_t)(equipped >> 8));
            for (int32_t i = 0; i < 2; i++) {
                side ^= 1;
                for (int32_t at = 0; at < 5; at++) {
                    if (CALL(Target_NewEquipHolder, effect, cause, (at & 0xff) << 8 | side) != 0) {
                        CALL(Effect_AddTarget, effect, side, at);
                        return 1;
                    }
                }
            }
            return 1;
        }

        uint32_t equip = CALL(Effect_GetTarget, effect, 0);
        Place *moved = PLACE_OF(equip, (equip >> 8) & 0xff);
        uint32_t name = CALL(Card_Name, moved->card.id);
        char *shown = (char *)(guest_frame() + 0x14);
        /* "Designate the monster that you wish to switch over %s." */
        CALL(Format_ExpandString, shown, 0x8c, name);
        CALL(Dialog_SetText, shown);
        break;

    case 3: {   /* the player picks the new monster */
        CALL(Hint_WrongTarget);
        uint32_t clicked = CALL(Pick_ClickedOn, 0xe000e0);
        uint32_t player = Cursor_Player;
        if (clicked == 0)
            return 0;
        uint32_t place = Cursor_Index + Cursor_Place;
        if (CALL(Target_NewEquipHolder, effect, cause, (uint8_t)Cursor_Player | (place & 0xff) << 8) == 0)
            return 0;
        if (CALL(Ask_ConfirmTarget, effect, player, place) == 0)
            return 0;
        break;
    }

    default:
        return 1;
    }

    TailorAsk_NextStep();
    return 0;
}

GAME_FN(0x595a90, CDECLCALL, uint32_t, Ask_SpearCretin, (Effect *effect, Effect *cause))
{
    if (effect->part != 2) {
        return 1;
    }
    return CALL(Ask_GraveCardForBoth, effect, cause);
}

/* what the question carries along and what the players' answers come back into */
struct GraveAsk {
    uint16_t card;          /* 0x00 the monster that may be summoned */
    uint8_t player;         /* 0x02 bit 0: with the round count, who is asked */
    uint8_t unknown3;
    uint16_t info;          /* 0x04 bits 5..12 go with the question, bit 15: an answer was stored */
    uint16_t answer[2][2];  /* 0x06 both players' picks, the two halves of the picked card word */
};

// Asks both players in turn to special summon a monster from their own graveyard.
GAME_FN(0x595ac0, CDECLCALL, uint32_t, Ask_GraveCardForBoth, (struct GraveAsk *ask)) {
    uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
    uint32_t player = (ask->player & 1u) ^ (state >> 8);   /* the byte above the step counts the rounds */
    uint32_t step = state & 0xff;

    switch (step) {
    case 0:
        ask->info &= 0x1fff;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) &= 0xff;    /* forget the round count */
        break;

    case 1:
        if (CALL(Field_CountFreeZones, player) != 0 && CALL(Player_CanSpecialSummon, player) != 0) {
            uint32_t kind = CALL(Card_Kind, ask->card);
            if (CALL(Selection_Build, player, kind, (ask->info & 0x1fe0) >> 5) != 0) {
                CALL(Question_SummonFromGrave, player, ask->card, (ask->info & 0x1fe0) >> 5);
                Ask_TargetStep += 1;
                return 0;
            }
        }
        GAME_VAR(uint32_t, ADDR(Question_Result2)) &= 0xffff0000u;   /* nothing was picked */
        Question_Result = 0;
        Ask_TargetStep += 2;
        return 0;

    case 2: {
        /* the pick comes back as a card word split over the two result globals */
        uint32_t picked = Question_Result | (uint32_t)Question_Result2 << 16;
        uint32_t kind = CALL(Card_Kind, picked & 0xfff);

        CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_GRAVE_CARD), kind, Card_Serial(picked), 0);
        CALL(Event_Post, EVENT_OF(player, EVENT_LOOK_AT_CARD), player, PLACE_GRAVE, 0);
        break;
    }

    case 3:
        ask->answer[player][0] = Question_Result;
        ask->answer[player][1] = Question_Result2;
        ask->info = (ask->info & 0x1fff) | 0x8000;

        state = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
        uint32_t next_round = (state & 0xff00u) + 0x100u;
        uint32_t old_step = Ask_TargetStep;
        uint32_t mixed = next_round ^ old_step;

        if ((mixed & 0xff00u) < 0x200u) {   /* the round count started at 0 or wrapped past 0xff */
            state = (((next_round >> 8) & 0xffu) << 8) | 1u;
        } else {
            state = mixed ^ (((old_step + 1u) ^ old_step) & 0xffu);
        }
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) = state;
        return 0;

    default:
        return 1;
    }

    Ask_TargetStep += 1;
    return 0;
}

/* Asks which monster type to declare, then posts the answer as a value. */
GAME_FN(0x595ce0, CDECLCALL, uint32_t, Ask_DeclareType, (Effect *effect))
{
    uint8_t step = Ask_TargetStep;

    if (step == 0) {
        effect->flags &= 0x1fff;
        CALL(Question_MonsterType, effect->player, effect->id);
    } else if (step == 1) {
        uint16_t from = effect->from;
        uint32_t packed = ((uint32_t)(uintptr_t)effect & 0xffff0000u) | from;
        CALL(Event_Post, (packed << 15) | EVENT_SET_VALUE, effect->place, (uint16_t)(Question_Result + 1), 0u);
    } else {
        return 1;
    }

    /* the step counts in one byte, so add 1 without a carry into the byte above it */
    step = Ask_TargetStep;
    GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) ^= (uint16_t)((uint8_t)(step + 1) ^ step);
    return 0;
}

/* the low byte of the word is the step, the bytes above it stay */
static inline void BackupAsk_NextStep(void) {
    uint32_t word = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
    GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = word ^ (uint8_t)((word + 1) ^ word);
}

/* Lets the player pick monsters from the graveyard for Backup Soldier. */
GAME_FN(0x595d60, CDECLCALL, uint32_t, Ask_BackupSoldier, (Effect *effect)) {
    uint32_t word = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));

    switch ((uint8_t)word) {
    case 0:
        effect->flags &= 0x1fff;    /* target_count = 0 */
        if (CALL(Selection_Build, FIELD(uint8_t, effect, 2) & 1, KIND_BACKUP_SOLDIER, 0) == 0)
            return 1;
        break;

    case 1:
        if (!IS_COMPUTER(effect->player))
            CALL(Dialog_SetText, STR(0x37, "Select a Monster card that you wish to add to your hand."));
        break;

    case 2: {
        CALL(Selection_Open, effect->player, 0x1a, KIND_BACKUP_SOLDIER, 0);
        uint32_t now = GAME_VAR(uint32_t, ADDR(Ask_TargetStep));
        /* on to the next step, and the count of cards above it starts at 0 */
        GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (now & 0xffff0000) | (uint8_t)(now + 1);
        return 0;
    }

    case 3: {   /* one picked card a time, counted in the second byte of the word */
        uint8_t step = (uint8_t)word;
        uint16_t next = (uint16_t)((word & 0xff00) + 0x100);
        uint16_t counted = (uint16_t)(next ^ step);
        uint8_t done = (uint8_t)(word >> 8);

        GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (word & 0xffff0000) | counted;

        if (done < Dialog_Answer) {
            uint32_t *picked = (uint32_t *)(uintptr_t)CALL(Selection_GetEntryByNumber, next >> 8);
            uint32_t card = *picked;

            uint32_t serial = (card >> 12 & 1) + (card >> 24 & 0x7f) * 2;
            uint32_t kind = CALL(Card_Kind, card & 0xfff);
            CALL(Event_Post, (uint32_t)(effect->from & 1) << 15 | EVENT_SHOW_GRAVE_CARD, kind, serial, 0);

            uint16_t from = effect->from;
            CALL(Event_Post, (uint32_t)from << 15 | EVENT_LOOK_AT_CARD, from & 1, PLACE_GRAVE, 0);

            /* the card is read again after the calls */
            uint32_t again = *picked;
            CALL(Effect_PushTarget, effect, (again >> 12 & 1) + (again >> 24 & 0x7f) * 2);
            return 0;
        }

        /* no more cards: on to the next step */
        uint8_t changed = (uint8_t)((uint8_t)(step + 1u) ^ step);
        GAME_VAR(uint32_t, ADDR(Ask_TargetStep)) = (word & 0xffff0000) | (uint16_t)(counted ^ changed);
        return 0;
    }

    default:
        return 1;
    }

    BackupAsk_NextStep();
    return 0;
}
