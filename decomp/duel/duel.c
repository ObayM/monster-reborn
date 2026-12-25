/* Beginning, turns, winning and the end of a duel */
#include "../types/cursor.h"
#include "../types/net.h"

/* advances the global phase word at Duel_TurnStep and dispatches the per-phase game actions */
static void State_Advance(void)
{
    uint16_t w = Duel_TurnStep;
    uint32_t hi = (uint32_t)(w & 0xff00);
    uint32_t lo = (uint32_t)(w & 0xff);
    uint32_t nw = (hi + 0x100u) ^ lo;
    Duel_TurnStep = (uint16_t)nw;
}

GAME_FN(0x5a41c0, CDECLCALL, uint32_t, DrawPhase_Run, (void))
{
    uint32_t a = GAME_VAR(uint32_t, ADDR(Duel_Phase)) & 1u;
    uint32_t state = (uint32_t)Duel_TurnStep;
    uint32_t phase = state >> 8;

    if (phase > 3u)
        return 1u;

    switch (phase) {
    case 0: {
        uint32_t val = *(uint32_t *)(ADDR(Player_State) + (a & 1u) * 0xd44u);
        if ((val & 2u) != 0 || (val & 0x800000u) != 0) {
            CALL(Player_ChangeFlag, a, 1u, 0u);
            return 1u;
        }
        {
            uint32_t mask = (a != 0 ? 0x8000u : 0u) | 0x50u;
            CALL(Event_Post, mask, 0u, 0u, 0u);
        }
        State_Advance();
        return 0u;
    }
    case 1: {
        int32_t res = (int32_t)CALL(Player_FindMark, a, 0x520u);
        uint32_t b;
        uint32_t cnt;
        if (res < 0) {
            State_Advance();
            return 0u;
        }
        b = (uint32_t)*(uint8_t *)(ADDR(Player_MarkValue) + 2u * (uint32_t)res + 0xd44u * (a & 1u));
        if ((b & 1u) != a) {
            State_Advance();
            return 0u;
        }
        cnt = (uint32_t)Duel_Turn;
        if ((int32_t)cnt < (int32_t)(b >> 1)) {
            State_Advance();
            return 0u;
        }
        (void)CALL(Player_DropMark, 0u, 0x520u, 0u);
        (void)CALL(Player_DropMark, 1u, 0x520u, 0u);
        return 0u;
    }
    case 2:
        (void)CALL(Player_Draw, a, 1u);
        State_Advance();
        return 0u;
    case 3:
        (void)CALL(Trigger_Post, a, 1u, 0u);
        State_Advance();
        return 0u;
    }
    return 1u;
}

GAME_FN(0x5a59b0, CDECLCALL, uint32_t, TurnStart_Run, (void)) {
    uint32_t side = Duel_Phase & 1;
    uint32_t state = Duel_TurnStep >> 8;

    if (state != 0) {
        if (state == 1) {
            if (CALL(Player_HasMark, side, 0x517) != 0) {
                CALL(Player_ChangeFlag, side, 0x17, 1);
            }
        }
        return 1;
    }

    CALL(Event_Post, side ? 0x8001u : 1u, 0, 0, 0);

    {
        uint32_t word = Duel_TurnStep;
        uint32_t low = GAME_VAR(uint8_t, ADDR(Duel_TurnStep));
        word = ((word & 0xff00u) + 0x100u) ^ (low & 0xffu);
        Duel_TurnStep = (uint16_t)word;
    }
    return 0;
}

static uint32_t go_to_turn_substep(uint32_t substep)
{
    Duel_TurnStep = (uint16_t)((Duel_TurnStep & 0xff) | substep << 8);
    return 0;
}

static uint16_t one_substep_on(uint16_t step)
{
    return (uint16_t)(((uint32_t)(step & 0xff00) + 0x100) ^ (uint32_t)(step & 0xff));
}

static uint32_t next_turn_substep(void)
{
    Duel_TurnStep = one_substep_on(Duel_TurnStep);
    return 0;
}

/* main phases and battle of a player who isn't the computer */
GAME_FN(0x5a5a40, THISCALL, uint32_t, MainPhase_Run, (void *self)) {
    switch (Duel_TurnStep >> 8) {
    case 0: {
        uint16_t phase = DUEL.phase.word;
        uint32_t player_state = (phase & 1) ? Player1_State : Player_State;
        if (player_state & 0x800000) return 1;
        CALL(Event_Post, (uint32_t)(phase & 1) << 15 | EVENT_SHOW_MAIN1_PHASE, 0, 0, 0);
        uint16_t step = Duel_TurnStep;
        Menu_State &= 0xfffc;
        Duel_TurnStep = one_substep_on(step);
        return 0;
    }
    case 10:
        if (CALL(Player_CanBattle, DUEL.phase.player) != 0) {
            CALL(Dialog_SetText, 0xe5);
            CALL(Dialog_SetKind, DIALOG_THREE_CHOICES, 2);
            return go_to_turn_substep(20);
        }
        CALL(Dialog_SetText, 0xe6);
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        return next_turn_substep();
    case 11:
        if (Dialog_Answer != 0) return 1;
        return go_to_turn_substep(1);
    case 20: {
        uint16_t answer = Dialog_Answer;
        if (answer == 0) {
            DUEL.skip_main2 = 0;
            DUEL.phase.battle_step = 0;
            return next_turn_substep();
        }
        if (answer == 1) return 1;
        return go_to_turn_substep(1);
    }
    case 21:
        if (CALL(Battle_Run, DUEL.phase.player) == 0) return 0;
        if (DUEL.skip_main2) return 1;
        CALL(Event_Post, ((uint32_t)self & 0xffff0000) | EVENT_OF(DUEL.phase.player, EVENT_SHOW_MAIN2_PHASE), 0, 0, 0);
        return go_to_turn_substep(1);
    default: {
        if (CALL(Menu_RunAtCursor) != 0) return 0;
        if (Input_Pressed & INPUT_CANCEL) go_to_turn_substep(10);
        uint32_t clicked = CALL(Phase_GetClicked);
        if (clicked == PHASE_BATTLE) {
            CALL(Sound_PlayMenu, 1);
            uint16_t step = Duel_TurnStep;
            DUEL.skip_main2 = 0;
            DUEL.phase.battle_step = 0;
            Duel_TurnStep = (uint16_t)((step & 0xff) | 0x1500);
            return 0;
        }
        if (clicked == PHASE_END) {
            CALL(Sound_PlayMenu, 1);
            return 1;
        }
        return 0;
    }
    }
}

/* end-of-turn steps, one per call: first the flags are cleared, then the next turn begins */
GAME_FN(0x5a8a50, CDECLCALL, uint32_t, TurnEnd_Run, (void)) {
    uint32_t player = Duel_Phase & 1;
    uint32_t step = (Duel_TurnStep >> 8) & 0xff;

    if (step <= 1) {
        CALL(Event_Post, EVENT_OF(player, step == 0 ? EVENT_CLEAR_TURN_FLAGS : EVENT_NEXT_TURN), 0, 0, 0);

        uint16_t word = Duel_TurnStep;
        Duel_TurnStep = (word & 0xff) | ((word + 0x100) & 0xff00);
    }
    return 0;
}

/* wipes every duel variable and deals fresh decks for both players */
GAME_FN(0x5b9e50, CDECLCALL, uint32_t, Duel_Reset, (void)) {
    CALL(MemZero, ADDR(DUEL), sizeof(DUEL));
    CALL(MemZero, ADDR(Cursor_WasMoved), 0x34);
    CALL(MemZero, ADDR(Selection_Reason), 0x308);
    CALL(MemZero, ADDR(Dialog_Answer), 2);
    CALL(MemZero, ADDR(Event_Current), 0x814);
    CALL(MemZero, ADDR(Summon_Target), 0x14);
    CALL(MemZero, ADDR(Waiting_Effects), 0x48c);
    CALL(MemZero, ADDR(Battle_State), 0x14c);
    CALL(MemZero, ADDR(Cpu_MainStep), 0x5b4);
    if (CALL(Duel_IsNetGame) == 0) {
        CALL(MemZero, ADDR(Net_Message), 0x33c);
    } else {
        Duel_Phase |= 0x10;
    }
    CALL(Deck_PutAllCards, 0);
    CALL(Deck_PutAllCards, 1);
    CALL(Deck_Shuffle, (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 3) & 1, 8);
    CALL(Deck_Shuffle, 1 - ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 3) & 1), 8);
    Player_LifePoints = 8000;
    Player1_LifePoints = 8000;
    return 1;
}

GAME_FN(0x5b9f50, CDECLCALL, uint32_t, Duel_Begin, (void)) {
    uint8_t al = Duel_Seats;
    uint16_t fa = GAME_VAR(uint16_t, ADDR(Duel_Phase));

    GAME_VAR(uint16_t, ADDR(Duel_Terrain)) &= 0xffefu;
    fa = (uint16_t)((fa & 0xfffeu) | ((uint32_t)(al >> 3) & 1u));
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) = fa;

    uint32_t st = GAME_VAR(uint32_t, ADDR(Duel_Seats));
    if ((st & 0x180u) == 0x80u) {
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) &= 0xfdffu;
        CALL(Event_ReadReplay, 0);
        return 1;
    }

    if ((fa & 0x10u) != 0) {
        uint8_t t = (uint8_t)((uint8_t)(~al) ^ (uint8_t)fa);
        if ((t & 1u) == 0)
            return 1;
    }
    if ((Duel_TurnStep >> 8) != 0)
        return 1;

    CALL(Event_Post, 0x14, 0, 0, 0);
    CALL(Event_Post, 0x10, 0, 0, 0);

    uint16_t fa2 = GAME_VAR(uint16_t, ADDR(Duel_Phase));
    uint32_t ev1 = (((uint32_t)fa2 << 15) & 0xffffu) | 0x61u;
    CALL(Event_Post, ev1, 0, 5, 0);

    uint8_t fa3 = Duel_Phase;
    CALL(Event_Post, ((fa3 & 1u) == 0u) ? 0x8061u : 0x61u, 0, 5, 0);

    uint16_t fe = Duel_TurnStep;
    uint32_t edx = (fe & 0xff00u) + 0x100u;
    edx ^= (uint32_t)(fe & 0xffu);
    Duel_TurnStep = (uint16_t)edx;
    return 0;
}

/* what happens by itself after cards moved, 1 while there was something */
GAME_FN(0x5ba060, CDECLCALL, uint32_t, Field_Settle, (void)) {
    if (DUEL.phase.over_net && SEATS.viewer != DUEL.phase.player) return 0;
    if (CALL(Field_UpdateNegation)) return 1;
    CALL(Field_RunCastleOfDarkIllusions, 0xffffffff);
    if (CALL(Field_RunDragonCaptureJar)) return 1;
    if (CALL(Field_RunSolemnWishes)) return 1;
    if (CALL(Field_RunMagicThorn)) return 1;
    if (CALL(Field_RunCoffinSeller)) return 1;
    if (CALL(Field_RunRapidFireMagician)) return 1;
    if (CALL(Field_RunCardOfSafeReturn)) return 1;
    if (CALL(Field_RunCallOfTheDark)) return 1;
    if (!(DUEL.flags & (1 << DUEL_FLAG_IN_DAMAGE)) && CALL(Field_RunOrichalcosShunoros)) return 1;

    for (uint32_t i = 0; i < 2; i++) {
        uint32_t player = DUEL.phase.player ^ i;
        if (CALL(Player_HandIsShown, player)) {
            CALL(Player_ChangeFlag, player, PLAYER_FLAG_HAND_OPEN, 1);
            CALL(Player_ChangeFlag, player, PLAYER_FLAG_SHUFFLE_HAND, 1);
        } else {
            CALL(Player_ChangeFlag, player, PLAYER_FLAG_HAND_OPEN, 0);
            if (PLACE_OF(player, PLACE_ITSELF)->state & (1 << PLAYER_FLAG_SHUFFLE_HAND)) CALL(Hand_PostShuffle, player);
        }
    }

    for (uint32_t i = 0; i < 2; i++) {
        uint32_t player = DUEL.phase.player ^ i;
        for (uint32_t slot = 0; slot < 5; slot++) {
            Place *place = PLACE_OF(player, slot);
            if (place->card.id) {
                if (!place->face_up) CALL(Monster_KeepController, player, slot);
                CALL(Monster_SettleEquips, player, slot);
                if (CALL(Monster_SettleController, player, slot)) return 1;
            }
        }
    }
    return 0;
}

/* 1 won, 2 lost, 3 draw */
GAME_FN(0x5bbf60, CDECLCALL, uint32_t, Duel_GetResult, (void)) {
    return (Duel_Phase >> 6) & 3;
}

/* all five pieces of Exodia in the hand */
GAME_FN(0x5bbf70, CDECLCALL, uint32_t, Player_HasExodia, (uint32_t player)) {
    if (CALL(Hand_CountKind, player, KIND_RIGHT_LEG_OF_THE_FORBIDDEN_ONE) == 0) return 0;
    if (CALL(Hand_CountKind, player, KIND_LEFT_LEG_OF_THE_FORBIDDEN_ONE) == 0) return 0;
    if (CALL(Hand_CountKind, player, KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE) == 0) return 0;
    if (CALL(Hand_CountKind, player, KIND_LEFT_ARM_OF_THE_FORBIDDEN_ONE) == 0) return 0;
    return CALL(Hand_CountKind, player, KIND_EXODIA_THE_FORBIDDEN_ONE) != 0;
}

/* Destiny Board on the table and its three Spirit Messages face up */
GAME_FN(0x5bbfd0, CDECLCALL, uint32_t, Player_HasDestinyBoard, (uint32_t player)) {
    if (CALL(Field_CountActive, player, KIND_DESTINY_BOARD) == 0) return 0;
    if ((int32_t)CALL(Field_FindFaceUpSpell, player, KIND_SPIRIT_MESSAGE_I) < 0) return 0;
    if ((int32_t)CALL(Field_FindFaceUpSpell, player, KIND_SPIRIT_MESSAGE_N) < 0) return 0;
    if ((int32_t)CALL(Field_FindFaceUpSpell, player, KIND_SPIRIT_MESSAGE_A) < 0) return 0;
    return (int32_t)CALL(Field_FindFaceUpSpell, player, KIND_SPIRIT_MESSAGE_L) >= 0;
}

/* the word at a player's banished count, the bits of Player_Endings are in its high byte */
#define ENDINGS(player) (*(uint16_t *)(ADDR(Player_BanishedCount) + (uint32_t)(player) * sizeof(Player)))
#define LIFE(player) (*(uint16_t *)(ADDR(Player_LifePoints) + (uint32_t)(player) * sizeof(Player)))

/* a result as it sits in the phase word */
#define RESULT_BITS(result) ((result) << 6)

/* Decides the duel by an empty deck, Exodia, the Destiny Board or life points and stores the result for the player
 * on this screen in the phase word. Returns 1 when the duel is over */
GAME_FN(0x5bc050, CDECLCALL, uint32_t, Duel_CheckWin, (void)) {
    uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
    uint8_t phase = Duel_Phase;
    uint16_t word;
    uint32_t viewer, other, has;

    /* over the network only the screen of the player whose turn it is decides */
    if ((phase & 0x10) && !((((uint8_t)~(uint8_t)seats) ^ phase) & 1))
        return 0;
    do {
        if ((Player_BanishedCount & 0x100) || (Player1_BanishedCount & 0x100)) {
            viewer = seats & 1;
            word = DUEL.phase.word;
            word |= RESULT_BITS(RESULT_DRAW);
            DUEL.phase.word = word;
            if (!(ENDINGS(viewer) & 0x100)) {
                word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_WON);
                DUEL.phase.word = word;
            }
            other = (~seats) & 1;
            if (ENDINGS(other) & 0x100) break;
            word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_LOST);
            DUEL.phase.word = word;
            break;
        }

        has = CALL(Player_HasExodia, seats & 1);
        seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        viewer = seats & 1;
        other = (~seats) & 1;
        ENDINGS(viewer) = (uint16_t)(((has & 1) << 9) | (ENDINGS(viewer) & 0xfdff));
        has = CALL(Player_HasExodia, other);
        seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        viewer = seats & 1;
        other = (~seats) & 1;
        ENDINGS(other) = (uint16_t)(((has & 1) << 9) | (ENDINGS(other) & 0xfdff));

        if ((Player_BanishedCount & 0x200) || (Player1_BanishedCount & 0x200)) {
            word = DUEL.phase.word;
            word |= RESULT_BITS(RESULT_DRAW);
            DUEL.phase.word = word;
            if (!(ENDINGS(other) & 0x200)) {
                word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_WON);
                DUEL.phase.word = word;
            }
            if (ENDINGS(viewer) & 0x200) break;
            word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_LOST);
            DUEL.is_over = 1;
            DUEL.phase.word = word;
            return 1;
        }

        has = CALL(Player_HasDestinyBoard, seats & 1);
        seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        viewer = seats & 1;
        other = (~seats) & 1;
        ENDINGS(viewer) = (uint16_t)(((has & 1) << 10) | (ENDINGS(viewer) & 0xfbff));
        has = CALL(Player_HasDestinyBoard, other);
        seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        viewer = seats & 1;
        other = (~seats) & 1;
        ENDINGS(other) = (uint16_t)(((has & 1) << 10) | (ENDINGS(other) & 0xfbff));

        if ((Player_BanishedCount & 0x400) || (Player1_BanishedCount & 0x400)) {
            word = DUEL.phase.word;
            word |= RESULT_BITS(RESULT_DRAW);
            DUEL.phase.word = word;
            if (!(ENDINGS(other) & 0x400)) {
                word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_WON);
                DUEL.phase.word = word;
            }
            if (ENDINGS(viewer) & 0x400) break;
            word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_LOST);
            DUEL.phase.word = word;
            break;
        }

        if (Player_LifePoints != 0 && Player1_LifePoints != 0)
            return 0;
        word = DUEL.phase.word;
        word |= RESULT_BITS(RESULT_DRAW);
        DUEL.phase.word = word;
        if (LIFE(viewer) > LIFE(other)) {
            word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_WON);
            DUEL.phase.word = word;
        }
        if (LIFE(viewer) >= LIFE(other)) break;
        word = (word & ~RESULT_BITS(RESULT_DRAW)) | RESULT_BITS(RESULT_LOST);
        DUEL.is_over = 1;
        DUEL.phase.word = word;
        return 1;
    } while (0);
    DUEL.is_over = 1;
    return 1;
}

/* the duel is over: post Exodia and Destiny Board wins, record the match result and show it,
 * or tell the other player the result over the net, then go on to the turn's next step */
GAME_FN(0x5bc3c0, CDECLCALL, uint32_t, Duel_Finish, (void)) {
    if (DUEL.phase.over_net && NET.other_finished)
        return 1;

    uint32_t step = Duel_TurnStep >> 8;
    if (step == 0) {
        if ((Player_BanishedCount & 0x200) || (Player1_BanishedCount & 0x200)) {
            uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
            uint32_t viewer = seats & 1;
            uint32_t player = (ENDINGS(viewer) & 0x200) ? viewer : ~seats & 1;
            CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_EXODIA), 0, 0, 0);
        }
        if ((Player_BanishedCount & 0x400) || (Player1_BanishedCount & 0x400)) {
            uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
            uint32_t viewer = seats & 1;
            uint32_t player = (ENDINGS(viewer) & 0x400) ? viewer : ~seats & 1;
            CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_DESTINY_BOARD), 0, 0, 0);
        }
        CALL(Match_AddResult, (Duel_Phase >> 6) & 3);
        uint32_t result = (Duel_Phase >> 6) & 3;
        if (result == RESULT_WON) {
            uint32_t number = GAME_VAR(uint32_t, ADDR(Duel_Seats)) << 15 | EVENT_SHOW_RESULT;
            CALL(Event_Post, number, 0, 0, 0);
        } else if (result == RESULT_LOST) {
            uint32_t number = GAME_VAR(uint32_t, ADDR(Duel_Seats)) << 15 | EVENT_SHOW_RESULT;
            CALL(Event_Post, number, 1, 0, 0);
        } else if (result == RESULT_DRAW) {
            uint32_t number = GAME_VAR(uint32_t, ADDR(Duel_Seats)) << 15 | EVENT_SHOW_RESULT;
            CALL(Event_Post, number, 2, 0, 0);
        }
    } else if (step == 1) {
        if (Event_Count != 0)
            return 0;
        if (!DUEL.phase.over_net)
            return 1;
        CALL(Net_SendWords, NET_RESULT, (Duel_Phase >> 6) & 3, 0, 0);
    } else {
        return 0;
    }

    uint16_t turn_step = Duel_TurnStep;
    Duel_TurnStep = (uint16_t)(((turn_step & 0xff00) + 0x100) ^ (turn_step & 0xff));
    return 0;
}

/* runs the turn step the low byte of Duel_TurnStep picks, and goes on to the next one when it's done */
GAME_FN(0x5bc5d0, CDECLCALL, uint32_t, Player_RunTurn, (void)) {
    uint32_t step = GAME_VAR(uint32_t, ADDR(Player_TurnSteps) + (Duel_TurnStep & 0xff) * 4);
    if (step == 0)
        return 1;
    if (CALL_CDECL(step))
        Duel_TurnStep = (uint8_t)(Duel_TurnStep + 1);
    return 0;
}

/* one step of the turn: first whatever is still going on, then the player's or the computer's own step */
GAME_FN(0x5bc620, THISCALL, uint32_t, Duel_RunTurn, (uint32_t self)) {
    uint32_t player = DUEL.phase.player;
    uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));

    if ((seats & 0x180) == 0x80)        /* a replay */
        return (seats >> 9) & 1;

    if ((DUEL.phase.over_net && NET.other_finished) || DUEL.is_over)
        return 1;

    if (CALL(Dialog_Run))
        return 0;
    if (CALL(Question_Run))
        return 0;
    if (CALL(Summon_Run))
        return 0;
    if (CALL(Menu_Run))
        return 0;
    if (CALL(Chain_Run))
        return 0;
    if (CALL(Field_Settle))
        return 0;
    if (CALL(Duel_CheckWin))
        return 1;

    seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
    if (((seats & 0xff) >> 1 & 3) >> (player & 31) & 1) {
        CALL(Cpu_RunTurn);
        return 0;
    }
    if (DUEL.phase.over_net && player == (~seats & 1)) {
        CALL_CDECL(AT_Pending_Run);
        return 0;
    }
    CALL(Player_RunTurn);
    return 0;
}

/* runs the duel's current step; returns 1 while it has to wait for something */
GAME_FN(0x5bc700, CDECLCALL, uint32_t, Duel_Step, (void)) {
    uint32_t step_fn = GAME_VAR(uint32_t, ADDR(Duel_Steps) + 4 * ((GAME_VAR(uint32_t, ADDR(Duel_PhaseStep)) & 0xffff) >> 8));
    if (step_fn == 0) {
        /* the steps are over: the seats keep the duel's result and a replay is marked done */
        uint32_t result_bits = (uint8_t)(Duel_Phase >> 2) & 0x30;
        uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 0xfe4f;
        GAME_VAR(uint16_t, ADDR(Duel_Seats)) = (uint16_t)(result_bits | seats);
        return 1;
    }
    if (Duel_Phase & 0x10) {
        if (CALL(Net_Receive) == 0)
            return 1;
    }
    if (CALL(Selection_IsOpen) == 0)
        CALL(Cursor_MoveByKeys);
    if (CALL_CDECL(0x5bdc40) == 0 && CALL(Event_RunNext) == 0) {
        uint32_t step = (GAME_VAR(uint32_t, ADDR(Duel_PhaseStep)) & 0xffff) >> 8;
        if (CALL_THIS(GAME_VAR(uint32_t, ADDR(Duel_Steps) + 4 * step), step) != 0) {
            /* the step finished: on to the next one, and the turn step starts over */
            uint32_t phase_word = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));
            uint32_t low_byte = phase_word & 0xff;
            uint32_t next_word = ((phase_word & 0xff00) + 0x100) ^ low_byte;
            Duel_TurnStep &= 0xff;
            Duel_PhaseStep = (uint16_t)next_word;
        }
    }
    CALL(Zone_ShowBlocked);
    return 0;
}

/* the whole 32 bits, so that the word just written is read again */
#define SEATS_NOW GAME_VAR(uint32_t, ADDR(Duel_Seats))

/* Decides who sits where and whether the computer plays, then resets the duel. */
GAME_FN(0x5bfeb0, THISCALL, uint32_t, Duel_Init, (uint32_t self, uint32_t viewer, uint32_t first, uint32_t seed)) {
    CALL(Rand_SetSeed, seed);
    SEATS_NOW = 0;
    Duel_PrevInput = 0;
    Input_Pressed = 0;
    Input_Held = 0;
    uint16_t word = (uint16_t)((first & 1) << 3);       /* DuelSeats.first */
    SEATS.word = word;
    word ^= (uint16_t)(viewer & 1);                     /* DuelSeats.viewer */
    SEATS.word = word;

    uint32_t seats = SEATS_NOW;
    uint32_t computer = (1u << (1 - (seats & 1))) & 3;
    word = (uint16_t)((seats & 0xfff9) | (computer << 1));
    SEATS.word = word;
    if ((int32_t)Duel_Version < 1000) {
        word = (uint16_t)((SEATS_NOW & 0xfffd) | 4);    /* computer = 2 */
        SEATS.word = word;
    }

    switch (Duel_Mode) {
    case MODE_DUEL:
    case MODE_MATCH:
        word &= 0xfe7f;                                 /* replay = 0 */
        SEATS.word = word;
        break;
    case MODE_NETWORK:
        word &= 0xfe79;                                 /* computer = 0, replay = 0 */
        SEATS.word = word;
        break;
    case MODE_REPLAY:
    case 5:
    case 6:
        SEATS.word = (uint16_t)((SEATS_NOW & 0xfeff) | 0x80);   /* replay = 1 */
        break;
    case MODE_DEMO:
        SEATS.word = (uint16_t)((SEATS_NOW & 0xfe7f) | 6);      /* computer = 3, replay = 0 */
        break;
    }

    CALL(Duel_Reset);
    if (Duel_Mode == MODE_REPLAY && CALL(GameKeys_IsShiftHeld))
        SEATS.viewer ^= 1;
    return self;
}
