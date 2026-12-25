/* Scripted commands: flags, tutorial, dialogs, choices */
#include "../cards.h"
#include "../types/std.h"

/* sets or clears a bit in Duel_Flags depending on a flag, and clears bit 14 of Command_State */
GAME_FN(0x40b470, CDECLCALL, void, Command_ChangeDuelFlag, (void)) {
    uint32_t bit = Event_Arg1;
    if ((uint16_t)Event_Arg2 != 0) {
        uint32_t mask = 1u << bit;
        uint32_t state = Command_State & ~0x4000u;
        Duel_Flags |= mask;
        Command_State = state;
        return;
    }
    END_COMMAND();
    Duel_Flags &= ~(1u << bit);
}

/* turns one of a player's flag bits on or off as the event asks, and ends the command */
GAME_FN(0x40b4d0, CDECLCALL, void, Command_ChangePlayerFlag, (void)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t flag = Event_Arg1;
    uint32_t *state;

    player &= 1;
    /* the flag word of the player's own place: Player_State for player 0, 0xd44 bytes on for player 1 */
    state = (uint32_t *)(ADDR(Player_State) + player * 0xd44);
    if (GAME_VAR(uint16_t, ADDR(Event_Arg2)) != 0) {
        *state = *state | (1u << (flag & 31));
    } else {
        *state = *state & ~(1u << (flag & 31));
    }
    END_COMMAND();
}

/* sets or clears a bit of a place's state (Event_Arg1 the place, Event_Arg2 the flag), and ends the command */
GAME_FN(0x40b560, CDECLCALL, uint32_t, Command_ChangePlaceFlag, (void)) {
    /* the states of all places form one grid of dwords at Place_State: 0x24 dwords (0x90 bytes) per
     * place, 0x351 dwords (0xd44 bytes) per player, whose number is bit 15 of Event_Current */
    uint32_t word = Event_Current & 0xffffu;
    uint32_t place = Event_Arg1;
    uint32_t flag = Event_Arg2 & 0xffffu;
    uint32_t player = (word >> 15) & 1u;
    uint32_t bit = 1u << (flag & 31u);
    uint32_t *state = ((uint32_t *)ADDR(Place_State)) + place * 0x24u + player * 0x351u;
    if (Event_Arg3 != 0) {
        *state |= bit;
    } else {
        *state &= ~bit;
    }
    END_COMMAND();
    return Command_State;
}

/* starts the tutorial's bust-up animation on the side the event names, then waits for it to finish */
GAME_FN(0x40b610, CDECLCALL, uint32_t, Command_TutorialBustUp, (void)) {
    if (STEP != 0) {
        uint8_t *bust = FIELD(uint8_t *, DuelField_Instance, 0x133c);
        uint32_t running = VCALL(bust, 0x4);
        if ((running & 0xff) != 0) return running;
        END_COMMAND();
        return Command_State;
    }

    NEXT_STEP();
    uint8_t *bust = FIELD(uint8_t *, DuelField_Instance, 0x133c);
    return CALL(TutorialBustUp_SetSide, bust + 0xac, ARG(1));
}

/* advances the tutorial's bust-up animation, or clears its state on the first call */
GAME_FN(0x40b670, CDECLCALL, uint32_t, Command_ClearTutorialBustUp, (void)) {
    if (STEP != 0) {
        void *bust = FIELD(void *, DuelField_Instance, 0x133c);
        uint32_t busy = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, bust, 0), 4), bust);
        if (busy & 0xff) return busy;
        END_COMMAND();
        return Command_State;
    }

    NEXT_STEP();
    uint8_t *bust = FIELD(uint8_t *, DuelField_Instance, 0x133c);
    FIELD(uint8_t, bust, 0xc4) = 0;
    return (uint32_t)bust;
}

/* Shows the tutorial's text in a speech balloon; the next call waits until it has been read */
GAME_FN(0x40b6c0, CDECLCALL, uint32_t, Command_TutorialText, (void)) {
    uint32_t state = Command_State;
    if ((state & 0x7f) != 0) {
        uint8_t *balloon = FIELD(uint8_t *, DuelField_Instance, 0x133c);
        uint32_t read = VCALL(balloon, 0x04);
        if ((uint8_t)read != 0) {
            return read;
        }
        /* the balloon is gone: the command ends here */
        uint32_t cleared = Command_State & ~0x4000u;
        Command_State = cleared;
        return cleared;
    }

    /* count the command's step up, so the next call waits for the balloon instead */
    Command_State = state ^ (((state + 1) ^ state) & 0x7f);

    uint32_t message = Event_Arg1;
    uint32_t line = Event_Arg2 & 0xffff;
    uint32_t arg3 = Event_Arg3;

    /* where the balloon sits for each line of the script: x, y, and the tail it shows (0xffffffff: none) */
    uint32_t spots[27];
    spots[2] = 0xffffffff;
    spots[5] = 0xffffffff;
    spots[6] = 0x10;
    spots[8] = 0xffffffff;
    spots[9] = 0x10;
    spots[11] = 0xffffffff;
    spots[18] = 0x10;
    spots[21] = 0x10;
    spots[1] = 500;
    spots[7] = 500;
    spots[13] = 500;
    spots[14] = 4;
    spots[19] = 500;
    spots[26] = 4;
    spots[0] = 0x104;
    spots[3] = 0x104;
    spots[4] = 100;
    spots[10] = 100;
    spots[12] = 0x104;
    spots[15] = 0x104;
    spots[16] = 100;
    spots[17] = 5;
    spots[20] = 6;
    spots[22] = 100;
    spots[23] = 7;
    spots[24] = 0x104;
    spots[25] = 100;

    uint32_t text = CALL(Dialog_Text, message);
    uint32_t entry = line * 3;
    uint32_t option = (arg3 == 0) ? 1 : 0;
    uint32_t tail = spots[entry + 2];
    uint8_t *balloon = FIELD(uint8_t *, DuelField_Instance, 0x133c);
    uint32_t y = spots[entry + 1];
    uint32_t x = spots[entry];

    return CALL(Balloon_Show, balloon + 0x160, x, y, text, tail, option);
}

/* the tutorial's text: on the first step it clears a byte of the dialog, then waits until the dialog is idle */
GAME_FN(0x40b800, CDECLCALL, void, Command_ClearTutorialText, (void)) {
    if (STEP == 0) {
        NEXT_STEP();
        void *dialog = FIELD(void *, DuelField_Instance, 0x133c);
        FIELD(uint8_t, dialog, 0x170) = 0;
        return;
    }
    void *dialog = FIELD(void *, DuelField_Instance, 0x133c);
    if ((VCALL(dialog, 4) & 0xff) == 0)
        END_COMMAND();
}

/* the tutorial's spotlight: on the first step it shows a rectangle or a circle taken from the event's arguments */
GAME_FN(0x40b850, CDECLCALL, void, Command_TutorialFrame, (void)) {
    if (STEP) {
        void *dialog = FIELD(void *, DuelField_Instance, 0x133c);
        if ((VCALL(dialog, 4) & 0xff) == 0)
            END_COMMAND();
        return;
    }
    NEXT_STEP();

    uint32_t current = Event_Current;
    uint32_t args = Event_Arg2;
    uint8_t *spotlight = FIELD(uint8_t *, DuelField_Instance, 0x133c) + 0x224;
    uint8_t *frame = (uint8_t *)guest_frame();

    if (current & 0x8000) {
        int32_t arg1 = (int32_t)((current >> 16) & 0xffff);
        int32_t arg2 = (int32_t)(args & 0xffff);
        int32_t arg3 = (int32_t)((args >> 16) & 0xffff);
        int32_t arg1_tens = arg1 / 10;
        int32_t arg1_ones = arg1 % 10;
        int32_t arg2_hundreds = arg2 / 100;
        int32_t arg2_low = arg2 % 100;
        int32_t arg3_thousands = arg3 / 1000;
        int32_t arg3_low = arg3 % 1000;
        int32_t x = arg3_thousands + 10 * arg2_low;
        int32_t y = arg2_hundreds + 100 * arg1_ones;
        int32_t left = (x - arg1_tens) / 2;
        int32_t right = arg1_tens + left;
        int32_t top = (arg3_low - y) / 2;
        int32_t bottom = y + top;
        *(uint32_t *)(frame + 0x0) = (uint32_t)left;
        *(uint32_t *)(frame + 0x8) = (uint32_t)right;
        *(uint32_t *)(frame + 0x4) = (uint32_t)top;
        *(uint32_t *)(frame + 0xc) = (uint32_t)bottom;
        CALL(Spotlight_ShowRect, spotlight, frame + 0x8, frame + 0x0);
    } else {
        uint32_t x = (current >> 16) & 0xffff;
        uint32_t y = args & 0xffff;
        uint32_t radius = (args >> 16) & 0xffff;
        *(uint32_t *)(frame + 0xc) = y;
        *(uint32_t *)(frame + 0x8) = x;
        CALL(Spotlight_ShowCircle, spotlight, frame + 0x8, radius);
    }
}

/* hides the tutorial's spotlight: on the first step at once, otherwise once the dialog reports idle */
GAME_FN(0x40b9c0, CDECLCALL, uint32_t, Command_ClearTutorialFrame, (void)) {
    if (STEP == 0) {
        NEXT_STEP();
        return CALL_FAST(AT_Spotlight_Hide, FIELD(uint8_t *, DuelField_Instance, 0x133c) + 0x224, DuelField_Instance);
    }
    void *dialog = FIELD(void *, DuelField_Instance, 0x133c);
    uint32_t idle = VCALL(dialog, 4);
    if ((idle & 0xff) == 0) {
        END_COMMAND();
        return Command_State;
    }
    return idle;
}

/* counts the command's step up and ends the command once Event_Arg1 steps have passed */
GAME_FN(0x40BA20, CDECLCALL, uint32_t, Command_Wait, (void)) {
    uint32_t old_state = Command_State;
    uint32_t threshold = (uint32_t)Event_Arg1;
    uint32_t state = old_state ^ (((old_state + 1) ^ old_state) & 0x7F);

    Command_State = state;
    if ((old_state & 0x7F) >= threshold) {
        state &= 0xFFFFBFFF;
        Command_State = state;
    }
    return state;
}

/* remembers which card the tutorial should point at, and ends the command */
GAME_FN(0x40ba60, THISCALL, uint32_t, Command_SetTutorialTarget, (uint32_t event_word)) {
    uint8_t *view = (uint8_t *)FIELD(uint32_t, DuelField_Instance, 0x133c);
    uint32_t place = GAME_VAR(uint8_t, ADDR(Event_Arg2)) & 0x1f;
    uint32_t index = GAME_VAR(uint8_t, ADDR(Event_Arg3));
    uint32_t player = EVENTS.current.player;
    uint32_t spot = (event_word & 0xc000) | player;

    FIELD(uint32_t, view, 0x18) = Event_Arg1;
    FIELD(uint16_t, view, 0x10) = (uint16_t)(((index << 6) + place * 2) | spot);

    uint32_t state = Command_State & ~0x4000u;
    Command_State = state;
    return state;
}

/* waits until the cursor points at the card the tutorial asked for, then ends the command */
GAME_FN(0x40bad0, THISCALL, void, Command_WaitForCursor, (uint32_t entry_ecx)) {
    uint8_t *slot = (uint8_t *)guest_frame() + 0x10;
    *(uint32_t *)slot = entry_ecx;

    uint32_t player = (Event_Current & 0xffffu) >> 15;
    uint32_t place = Event_Arg2 & 0xffffu;
    uint32_t ask = Event_Arg1;
    uint32_t index = Event_Arg3;
    uint32_t self = Cursor_CardObject;

    if (self != 0) {
        uint16_t *found = (uint16_t *)CALL(CardView_GetSpot, self, slot);
        uint16_t val = *found;
        *(uint16_t *)slot = val;
        uint32_t spot = *(uint32_t *)slot & 0xffffu;

        if ((spot & 1u) != player) return;
        if ((spot >> 1 & 0x1fu) != place) return;
        if ((spot >> 6 & 0xffu) != index) return;

        CardView_HoverGlow = 1;
        if (ask != 0) {
            uint32_t pressed = (ask == 1) ? CALL(Input_HasConfirm) : CALL(Input_HasCancel);
            if (pressed == 0) return;
        }
        END_COMMAND();
        return;
    }

    if ((int32_t)place < 0x10) return;

    if (ask != 0) {
        uint32_t pressed = (ask == 1) ? CALL(Input_HasConfirm) : CALL(Input_HasCancel);
        if (pressed == 0) return;
    }
    END_COMMAND();
}

/* puts the command's card onto the table, shows it, and stamps it with the player's next copy number */
GAME_FN(0x40bbb0, CDECLCALL, uint32_t, Command_SetUpCard, (void)) {
    uint32_t event_word = Event_Current;    /* the player in bit 15, the place above it */
    uint32_t arg_word = Event_Arg2;         /* the card's kind below, how it goes down above */
    uint32_t player = (event_word & 0xffffu) >> 15;
    uint32_t place = (event_word >> 16) & 0xffffu;
    uint32_t kind = arg_word & 0xffffu;
    uint32_t how = (arg_word >> 16) & 0xffffu;

    uint32_t id = CALL(Card_FromKind, kind);
    uint32_t card_word = ((id & 0xfffu) | ((player & 1u) << 12)) | 0x4000u;     /* id, owner, was_summoned */

    uint32_t card_ptr = 0;
    int placed = 0;

    if ((int32_t)place < 5) {
        uint32_t defense = (uint32_t)((int32_t)how % 10);
        int32_t tens = (int32_t)how / 10;
        uint32_t face_up = (tens == 0) ? 1u : 0u;
        uint32_t zone, row;
        if ((int32_t)place < 10) {
            zone = (uint32_t)((int32_t)place % 5);
            row = (uint32_t)(((int32_t)place / 5) * 5);
        } else {
            zone = 0;
            row = place;
        }
        /* where the picture goes: player, row, zone and how the card lies */
        uint32_t flags = ((defense & 0xffu) & 1u) | ((face_up & 1u) << 1);
        uint32_t views = Duel_CardViews;
        uint32_t packed = (flags << 8) | (zone & 0xffu);
        packed = (packed << 5) | (row & 0x1fu);
        packed = (packed << 1) | (player & 1u);
        row = (row & 0xffff0000u) | (packed & 0xffffu);

        uint32_t view_id = CALL(Card_FromKind, kind) & 0xffffu;
        CALL(CardViews_Create, views, view_id, (uint32_t)&row);
        CALL(Place_PutMonster, player, (uint32_t)((int32_t)place % 5), (uint32_t)&card_word, defense, face_up);
        card_ptr = CALL(Card_At, player, place, 0);
        placed = 1;
    } else if (!((int32_t)place > 10)) {
        uint32_t face_up = (how == 0) ? 1u : 0u;
        uint32_t zone, row;
        if ((int32_t)place < 10) {
            zone = (uint32_t)((int32_t)place % 5);
            row = (uint32_t)(((int32_t)place / 5) * 5);
        } else {
            zone = 0;
            row = place;
        }
        zone &= 0xffu;
        row &= 0x1fu;
        uint32_t views = Duel_CardViews;
        uint32_t packed = zone | (face_up << 9);
        packed = (packed << 5) | row;
        packed = (packed << 1) | (player & 1u);
        uint16_t view = (uint16_t)(packed & 0xffffu);

        uint32_t view_id = CALL(Card_FromKind, kind) & 0xffffu;
        CALL(CardViews_Create, views, view_id, (uint32_t)&view);
        CALL(Place_PutSpell, player, place, (uint32_t)&card_word, face_up);
        card_ptr = CALL(Card_At, player, place, 0);
        placed = 1;
    }

    if (placed) {
        uint8_t *stamp_ptr = (uint8_t *)(ADDR(Player_SummonCount) + player * 0xd44u);   /* the player's copy counter */
        uint32_t stamp = *stamp_ptr;
        uint32_t on_table = *(uint32_t *)card_ptr;
        *(uint32_t *)card_ptr = (on_table & 0x80ffffffu) | ((stamp & 0x7fu) << 24);
        *(uint16_t *)stamp_ptr = (uint16_t)(*(uint16_t *)stamp_ptr + 1u);
    }

    uint32_t state = Command_State & ~0x4000u;
    Command_State = state;
    return state;
}

/* shows the event's message in a dialog, and ends the command once the duel screen has no panel for it */
GAME_FN(0x40be00, CDECLCALL, uint32_t, Command_ShowDialog, (void)) {
    char buf[256];
    uint32_t message = Event_Arg2 & 0xffff;
    uint32_t kind = Event_Arg1;
    uint32_t arg = Event_Arg3;

    if (STEP == 0) {
        NEXT_STEP();

        if (message >= 0xa9 && message <= 0xcb) {
            CALL(Text_Copy, buf, message);
            CALL(Text_Append, buf, STR(0x5eb5d8, "<BR>"));
            CALL(Text_Append, buf, 0xcc);
            CALL(Dialog_SetText, buf);
        } else if (message == 0x8c) {
            uint32_t name = CALL(Card_Name, CALL(Card_FromKind, arg));
            CALL(Format_ExpandString, buf, 0x8c, name);
            CALL(Dialog_SetText, buf);
        } else {
            CALL(Dialog_SetText, message);
        }

        if (kind == 8) {
            Question_Arg2 |= (arg >> 8) & 1;
            Discard_Left = (Discard_Left & ~0xffu) | (arg & 0xff);
        }

        YES_OR_NO(kind, arg);
        CALL(Dialog_Run);
    }

    void *panel = FIELD(void *, DuelField_Instance, 0x1308);
    if (!panel || !FIELD(uint8_t, panel, 4)) END_COMMAND();
    return (uint32_t)panel;
}

/* Shows the attacking card and waits for a target to be picked */
GAME_FN(0x40bf30, CDECLCALL, uint32_t, Command_PointAttack, (void)) {
    uint16_t attacker = Event_Arg1;
    CALL(AttackDisplay_SetAttacker, attacker);
    CALL(AttackDisplay_AwaitTarget);
    return END_COMMAND();
}

/* first step stores the tutorial dialog's wait time from the event; afterwards the command ends once it ran out */
GAME_FN(0x40bf60, CDECLCALL, void, Command_TutorialTimer, (void)) {
    uint32_t state = Command_State;
    if ((state & 0x7f) == 0) {
        uint32_t wait = Event_Arg2 << 16;
        Command_State = state + 1;
        wait += Event_Arg1;
        FIELD(uint32_t, FIELD(uint32_t, DuelField_Instance, 0x133c), 0x1c) = wait;
        return;
    }
    uint32_t dialog = FIELD(uint32_t, FIELD(uint32_t, DuelField_Instance, 0x133c), 0x1c);
    if (dialog == 0)
        Command_State = state & ~0x4000u;
}

/* Jumps to the event's label if the dialog was answered with the wanted value */
GAME_FN(0x40bfc0, CDECLCALL, uint32_t, Command_JumpIfAnswer, (void)) {
    if (Dialog_Answer == ARG(2))
        CALL(Command_JumpToLabel);
    return END_COMMAND();
}

/* Moves the replay to the wanted label, or back to its start if there is none */
GAME_FN(0x40bff0, CDECLCALL, uint32_t, Command_JumpToLabel, (void)) {
    uint16_t target = Event_Arg1;

    CALL(Replay_Rewind);
    while (!CALL(Replay_AtEnd)) {
        CALL(Replay_Advance);
        Event *event = (Event *)CALL(Replay_GetEvent);
        if (*(uint16_t *)event == EVENT_LABEL) {
            Event *label = (Event *)CALL(Replay_GetEvent);
            if (label->args[0] == target)
                return END_COMMAND();
        }
    }
    CALL(Replay_Rewind);
    return END_COMMAND();
}

GAME_FN(0x40c050, CDECLCALL, void, Command_Skip, (void)) {
    END_COMMAND();
}

GAME_FN(0x40c060, CDECLCALL, uint32_t, Command_LockTutorialInput, (void)) {
    CALL(Tutorial_SetLock, FIELD(void *, DuelField_Instance, 0x133c), Event_Arg1);
    return END_COMMAND();
}

/* opens a selection: the first step sets it up, later ones ask the field whether the pick is done and store the answer */
GAME_FN(0x40c090, CDECLCALL, uint32_t, Command_OpenSelection, (void)) {
    uint32_t current = Event_Current;
    uint32_t state = Command_State;
    uint32_t extra = Event_Arg2;
    uint32_t player = (current & 0xffff) >> 15;
    uint32_t kind = (current >> 16) & 0xffff;
    uint32_t count = extra & 0xffff;
    uint32_t picks = (extra >> 16) & 0xffff;

    if ((state & 0x7f) != 0) {
        uint32_t self = (uint32_t)DuelField_Instance;
        uint32_t listener = FIELD(uint32_t, self, 0x1308);
        uint32_t result = self;
        if (listener != 0) {
            result = CALL_FAST(FIELD(uint32_t, FIELD(uint32_t, listener, 0), 4), listener, state);
            if ((result & 0xff) != 0)
                return result;
            state = Command_State;
        }
        state &= ~0x4000u;
        Dialog_Answer = Selection_Picked;
        Command_State = state;
        return result;
    }

    state ^= ((state + 1) ^ state) & 0x7f;
    Command_State = state;
    if (picks == 0)
        picks = kind != KIND_BIG_EYE ? 6 : 11;
    return CALL(Selection_Open, player, picks, kind, count);
}

/* looks up the selection entry whose number matches Event_Arg2 and answers with that card's kind */
GAME_FN(0x40c140, CDECLCALL, uint32_t, Command_AnswerFromSelection, (void)) {
    if (Event_Arg1 == 1) {
        uint32_t wanted = Event_Arg2 & 0xffff;
        for (int index = 0; index < (int)CALL(Selection_GetCount); index++) {
            if (CALL(Selection_GetNumber, index) == wanted) {
                Dialog_Answer = (uint16_t)CALL(Card_Kind, CALL(Selection_GetCardValidated, index));
                break;
            }
        }
    }
    END_COMMAND();
    return STATE;
}

/* stores the id of the event's card kind in the card view and the card slot at the event's place */
GAME_FN(0x40c1b0, CDECLCALL, uint32_t, Command_SetCardId, (void)) {
    uint32_t player = PLAYER;
    uint32_t zone = ARG(1) & 0xff;
    uint32_t index = ARG(1) >> 8;
    uint16_t id = (uint16_t)CALL(Card_FromKind, ARG(2));

    uint32_t *view = (uint32_t *)CALL(CardViews_Get, player, zone, index);
    if (view != NULL) {
        uint32_t *vtbl = (uint32_t *)*view;
        CALL_THIS(vtbl[4], view, id);

        uint32_t *slot = (uint32_t *)CALL(Card_At, player, zone, index);
        *slot = (*slot & ~0xfffu) | (id & 0xfff);
    }

    END_COMMAND();
    return STATE;
}
