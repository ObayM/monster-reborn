/* Things that happened, and asking who answers them */
#include "../cards.h"
#include "../types/chain.h"
#include "../types/cursor.h"
#include "../types/net.h"

/* over the network, the other side holds its triggers back too */
GAME_FN(0x579810, CDECLCALL, void, Trigger_Hold, (void)) {
    uint32_t state = Trigger_State;
    if (state & 0x8000)
        return;
    if (DUEL.phase.over_net && SEATS.viewer != DUEL.phase.player) {
        uint32_t hold = 1;
        CALL(Net_Send, NET_TRIGGER_HOLD, &hold, 2);
        return;
    }
    uint8_t low = (uint8_t)state;
    uint8_t changed = (uint8_t)((state + 1) ^ low);
    GAME_VAR(uint16_t, ADDR(Trigger_State)) ^= (uint16_t)changed;
    if (low == 0) {
        GAME_VAR(uint16_t, ADDR(Trigger_State)) &= 0x80ff;
        Chain_AskState &= 0xdfff;
    }
}

/* one held trigger question is let go */
GAME_FN(0x579890, CDECLCALL, void, Trigger_Release, (void)) {
    uint32_t state = Trigger_State;
    if ((state & 0x8000) == 0) {
        uint8_t phase = Duel_Phase;
        if ((phase & 0x10) != 0 && ((Duel_Seats ^ phase) & 1) != 0) {
            uint32_t release = 0;
            CALL(Net_Send, NET_TRIGGER_HOLD, &release, 2);
            return;
        }
        /* one less trigger is held: only the low byte counts down */
        uint8_t low = GAME_VAR(uint8_t, ADDR(Trigger_State));
        GAME_VAR(uint16_t, ADDR(Trigger_State)) ^= (uint16_t)(((state - 1) ^ low) & 0xff);
    }
}

/* what the menu offers on a card while the game waits for an answer */
GAME_FN(0x5975c0, CDECLCALL, uint16_t, Chain_CardActions,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    switch (p3) {
    case 0:
    case 5:
        if (CALL(Effect_CanUseAt, p1, GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1u, p2, p3 + p4) != 0)
            return 8;
        return 0;

    case 0xb: {
        uint32_t elem = p4 + (p2 & 1u) * 0x351u;
        volatile uint16_t *rec = (volatile uint16_t *)(ADDR(Player_Hand) + elem * 4u);

        if ((int32_t)CALL(Card_SpellSpeed, (uint32_t)*rec & 0xfffu) <= 0)
            return 0;
        CALL(Hint_Set, 4u);
        if ((int32_t)CALL(Card_SpellSpeed, (uint32_t)*rec & 0xfffu) <= 1)
            return 0;
        if (CALL(Effect_CanUseInHand, p1, p2, p4) != 0)
            return 8;
        return 0;
    }

    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf: {
        uint32_t a = CALL(Menu_CanViewPile, p2, p3);
        uint32_t b = CALL(Menu_CanUsePile, p1,
                                Cursor_Player,
                                Cursor_Place);
        return ((a & 0xffffu) | (b & 0xffffu)) & 0xffffu;
    }

    default:
        return 0;
    }
}

/* is this card worth stopping for after what just happened? */
GAME_FN(0x5976f0, CDECLCALL, uint32_t, Chain_FitsMoment, (uint32_t player, uint32_t card, uint32_t trigger)) {
    switch (trigger) {
    case TRIGGER_DRAW_PHASE_OVER:
        if (IS_COMPUTER(player))
            return 1;
        if (player == DUEL.phase.player)
            return 0;
        return (uint16_t)CALL(Card_Type, card) == TYPE_TRAP;
    case TRIGGER_END_PHASE:
        if (IS_COMPUTER(player))
            return 1;
        return player != DUEL.phase.player;
    case TRIGGER_NORMAL_SUMMON:
    case TRIGGER_FLIP_SUMMON: {
        uint32_t kind = (uint16_t)CALL(Card_Kind, card);
        if (kind == KIND_CHAIN_DESTRUCTION || kind == KIND_TRAP_HOLE || kind == KIND_TORRENTIAL_TRIBUTE
                || kind == KIND_HOUSE_OF_ADHESIVE_TAPE || kind == KIND_EATGABOON)
            return 1;
        return CALL(Card_IsMonster, card) != 0;
    }
    case TRIGGER_SPECIAL_SUMMON: {
        uint32_t kind = (uint16_t)CALL(Card_Kind, card);
        if (kind == KIND_CHAIN_DESTRUCTION || kind == KIND_SHADOW_OF_EYES || kind == KIND_TORRENTIAL_TRIBUTE)
            return 1;
        return CALL(Card_IsMonster, card) != 0;
    }
    case TRIGGER_SET_OR_TURNED:
        return (uint16_t)CALL(Card_Kind, card) == KIND_SHADOW_OF_EYES;
    case TRIGGER_BATTLE_CALCULATED:
    case TRIGGER_BATTLE_DAMAGE:
    case TRIGGER_TARGET_FLIPPED:
    case 0x14:
    case TRIGGER_DESTROYED_IN_BATTLE:
        return CALL(Card_CheckIdSet, card, trigger);
    case TRIGGER_EFFECT_DAMAGE: {
        uint32_t kind = (uint16_t)CALL(Card_Kind, card);
        return kind == KIND_NUMINOUS_HEALER || kind == KIND_ATTACK_AND_RECEIVE;
    }
    case TRIGGER_ATTACK:
        return 1;
    case TRIGGER_BATTLE_ENDS:
        if (player == DUEL.phase.player)
            return 0;
        return (uint16_t)CALL(Card_Kind, card) == KIND_ULTIMATE_OFFERING;
    case TRIGGER_LINKED:
        return (uint16_t)CALL(Card_Kind, card) == KIND_ARMORED_GLASS;
    case TRIGGER_DRAWN:
        return (uint16_t)CALL(Card_Kind, card) == KIND_APPROPRIATE;
    case TRIGGER_LEFT_TABLE: {
        uint32_t kind = (uint16_t)CALL(Card_Kind, card);
        return kind == KIND_GUST || kind == KIND_DRIVING_SNOW || kind == KIND_MAJOR_RIOT || kind == KIND_MICHIZURE;
    }
    case TRIGGER_DISCARDED:
        return (uint16_t)CALL(Card_Kind, card) == KIND_FORCED_REQUISITION;
    default:
        return 0;
    }
}

/* does any card the player could use fit what just happened? */
GAME_FN(0x597a00, CDECLCALL, uint32_t, Chain_ShouldAsk, (uint32_t player)) {
    uint8_t effect_buf[0x14];

    for (int32_t side = 0; side < 2; side++) {
        uint8_t *place_ptr = (uint8_t *)(ADDR(Place_Card) + (uint32_t)(side & 1) * 0xd44);
        for (int32_t i = 0; i < 10; i++) {
            uint32_t id = *(uint16_t *)place_ptr & 0xfff;
            if ((uint16_t)id != 0) {
                if (CALL(Effect_CanUseAt, effect_buf, player, side, i) != 0) {
                    uint32_t index = (FIELD(uint32_t, effect_buf, 2) >> 6) & 0x3f;
                    if (CALL(Chain_FitsMoment, player, id, index) != 0)
                        return 1;
                }
            }
            place_ptr += 0x90;
        }
    }

    if ((Duel_Phase & 1) == player) {
        Player *who = PLAYER_OF(player);
        if (who->hand_count != 0) {
            int32_t k = 0;
            uint8_t *hand_ptr = (uint8_t *)who->hand;
            do {
                uint32_t id = *(uint16_t *)hand_ptr & 0xfff;
                if ((uint16_t)id != 0) {
                    if (CALL(Effect_CanUseInHand, effect_buf, player, k) != 0) {
                        uint32_t index = (FIELD(uint32_t, effect_buf, 2) >> 6) & 0x3f;
                        if (CALL(Chain_FitsMoment, player, id, index) != 0)
                            return 1;
                    }
                }
                k++;
                hand_ptr += 4;
            } while (k < (int32_t)who->hand_count);
        }
    }
    return 0;
}

/* the text of what just happened */
GAME_FN(0x597b50, CDECLCALL, uint32_t, Chain_DescribeTrigger, (uint8_t *text))
{
    uint8_t buf[256];
    uint32_t state;
    uint32_t slot;
    uint32_t kind;
    uint32_t info;
    uint32_t battle;
    uint32_t base;
    uint32_t fight;
    uint32_t defender;
    uint32_t target_place;
    uint32_t offset;
    uint32_t card_id;
    uint32_t name;
    uint32_t how;
    int code;

    *text = 0;
    state = Trigger_State;
    if ((state & 0x7f00) == 0)
        goto done;

    slot = (state >> 8) & 0x7f;
    kind = *(const uint8_t *)(ADDR(Trigger_Count) + slot);
    info = *(const uint32_t *)(ADDR(Trigger_Values) + slot * 4);

    if (kind - 1 > 0x1d)
        goto br;

    code = 0;
    switch (kind) {
    case TRIGGER_DRAW_PHASE_OVER:
        code = 0x102;
        break;
    case TRIGGER_END_PHASE:
        code = 0xfb;
        break;
    case TRIGGER_NORMAL_SUMMON:
    case TRIGGER_FLIP_SUMMON:
    case TRIGGER_SPECIAL_SUMMON:
    case TRIGGER_SET_OR_TURNED:
        if (kind == TRIGGER_NORMAL_SUMMON) base = 0xfc;
        else if (kind == TRIGGER_FLIP_SUMMON) base = 0xfe;
        else if (kind == TRIGGER_SPECIAL_SUMMON) base = 0x100;
        else base = 0xaf;
        code = (int)(base + (((info >> 8) & 1) ^ (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)));
        break;
    case 0xa:
        code = 0xb2;
        break;
    case 0xb:
        code = 0xb3;
        break;
    case 0xc:
        code = 0xb4;
        break;
    case TRIGGER_BATTLE_CALCULATED:
        battle = Battle_State;
        if ((battle & 0x3800) < 0x2001) {
            CALL(Format_PercentD, buf, 0x10a, info & 0xffff);
            CALL(Format_PercentD, text, buf, info >> 16);
        }
        goto br;
    case TRIGGER_BATTLE_DAMAGE:
        code = (int)(0xba - ((((~GAME_VAR(uint32_t, ADDR(Duel_Seats))) & 1) != ((info >> 24) & 0xf)) ? 1 : 0));
        break;
    case TRIGGER_EFFECT_DAMAGE:
        code = (int)(0xbd + ((((info >> 16) & 0xff) == ((~GAME_VAR(uint32_t, ADDR(Duel_Seats))) & 1)) ? 1 : 0));
        break;
    case TRIGGER_ATTACK:
        code = (int)(0xb6 + ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1) ^ (Battle_State & 1)));
        break;
    case TRIGGER_TARGET_FLIPPED:
        battle = Battle_State;
        if ((battle & 0x3800) < 0x2001) {
            fight = battle & 0xffff;
            defender = (fight >> 1) & 1;
            target_place = (fight >> 11) & 7;
            offset = defender * 0xd44 + target_place * 0x90;
            card_id = *(const uint16_t *)(ADDR(Place_Card) + offset) & 0xfff;
            if (card_id != 0 && (*(const uint8_t *)(ADDR(Place_Flags) + offset) & 2) != 0) {
                name = CALL(Card_Name, card_id);
                CALL(Format_ExpandString, text, 0xb1, name);
            }
        }
        goto br;
    case TRIGGER_DESTROYED_IN_BATTLE:
        code = 0xb8;
        break;
    case TRIGGER_BATTLE_ENDS:
        code = 0x110;
        break;
    case 0x17:
        code = 0xc1;
        break;
    case 0x18:
        code = 0xc2;
        break;
    case 0x19:
        code = 0xc3;
        break;
    case TRIGGER_LINKED:
        code = 0xc4;
        break;
    case TRIGGER_DRAWN:
        code = (int)(0xc5 + (((info & 0xff) == ((~GAME_VAR(uint32_t, ADDR(Duel_Seats))) & 1)) ? 1 : 0));
        break;
    case TRIGGER_LEFT_TABLE:
        if ((info & 0x4000) != 0) {
            code = 0x10b;
        } else {
            how = (info >> 18) & 0xf;
            if (how == 0xb)
                code = 0xc7;
            else if (how == 0xe)
                code = 0x10c;
            else
                goto br;
        }
        break;
    case TRIGGER_DECK_TO_GRAVE:
        code = 0xc8;
        break;
    case TRIGGER_DISCARDED:
        code = (int)(0xc9 + (((info & 0xff) == ((~GAME_VAR(uint32_t, ADDR(Duel_Seats))) & 1)) ? 1 : 0));
        break;
    default:
        goto br;
    }

    CALL(Text_Copy, text, code);
br:
    CALL(Text_Append, text, (const char *)STR(0x5eb5d8, "<BR>"));
done:
    return CALL(Text_Append, text, 0x10d);
}

/* Chain_AskState, read as four bytes and written back as two */
#define ASK_STATE GAME_VAR(uint32_t, ADDR(Chain_AskState))

/* these three change CHAIN_STATE.ask_triggered_step */
static inline void Triggered_SetStep(uint32_t step) {
    Chain_AskState = (uint16_t)((ASK_STATE & ~0x7e0) | step << 5);
}

static inline void Triggered_AddStep(int32_t by) {
    uint32_t state = ASK_STATE;
    Chain_AskState ^= (uint16_t)((((state & 0xffe0) + by * 0x20) ^ state) & 0x7e0);
}

static inline void Triggered_StepBack(void) {
    uint32_t state = ASK_STATE;
    Chain_AskState ^= (uint16_t)((((state & 0xffe0) - 1) ^ state) & 0x7e0);
}

/* asks whether to use an effect that was just set off */
GAME_FN(0x597e90, CDECLCALL, uint32_t, Chain_AskTriggered, (void)) {
    uint8_t message[0x104];     /* the question's text, and later what is sent over the network */

    switch (CHAIN_STATE.ask_triggered_step) {
    case 0:
        if (CALL(Duel_CheckWin) != 0)
            return 1;
        Chain_AskState &= 0xbfff;   /* was_used = 0 */
        CALL(MemZero, &CHAIN_STATE.trigger_answer, sizeof(Effect));
        CHAIN_STATE.trigger_answer.player = CHAIN_STATE.asked_player;
        if (CALL(Chain_ShouldAsk, CHAIN_STATE.asked_player) == 0)
            goto next_player;
        Triggered_AddStep(1);
        /* fall through */
    case 1: {
        uint32_t asked = CHAIN_STATE.asked_player;
        uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        uint32_t computer = (uint16_t)(((seats & 0xff) >> 1) & 3);
        if (((computer >> (asked & 15)) & 1) != 0) {
            if (CALL(Cpu_PickTriggered, CHAIN_STATE.asked_player) != 0) {
                Triggered_SetStep(0xb);
                return 0;
            }
            Triggered_SetStep(0x32);
            return 0;
        }
        if ((Duel_Phase & 0x10) != 0 && (uint16_t)asked == (uint16_t)(~seats & 1)) {
            Triggered_SetStep(0x14);
            return 0;
        }
        CALL(Chain_DescribeTrigger, message);
        CALL(Dialog_SetText, message);
        CALL(Dialog_SetKind, 1, 0);
        Triggered_AddStep(1);
        return 0;
    }
    case 2:
        if (Dialog_Answer == 0)
            goto next_player;
        Menu_State &= 0xfffc;       /* neither open nor picked */
        Triggered_SetStep(10);
        return 0;
    case 10:    /* the player points at the card to use */
        if (CALL(Cursor_IsOnCard) == 0 || (GAME_VAR(uint8_t, ADDR(Input_Pressed)) & 2) != 0) {
            DUEL.menu.is_open = 0;
            Menu_Cursor &= 0xff00;
            CALL(Pointer_HideAction);
            if ((Input_Pressed & 0x102) == 0)
                return 0;
            Triggered_SetStep(1);
            return 0;
        }
        if (CALL(Cursor_HasMoved) != 0 || !DUEL.menu.is_open) {
            uint32_t place = Cursor_Place;
            uint32_t player = Cursor_Player;
            uint32_t index = Cursor_Index;
            int show_menu = 0;
            switch (place) {
            case PLACE_MONSTER:
            case PLACE_SPELL:
            case PLACE_FIELD:
            case PLACE_HAND:
                if ((uint16_t)CALL(Cursor_GetCard) != 0 && CALL(Cursor_IsOnCard) != 0)
                    show_menu = 1;
                break;
            case PLACE_FUSION:
            case PLACE_DECK:
            case PLACE_GRAVE:
            case PLACE_BANISHED:
                show_menu = 1;
                break;
            }
            if (show_menu) {
                Menu_Cursor &= 0xff00;
                uint16_t actions = (uint16_t)CALL(Chain_CardActions, &CHAIN_STATE.trigger_answer, player, place, index);
                Menu_Actions = actions;
                DUEL.menu.is_open = actions != 0;
            }
            CALL(Cursor_Remember);
            if (!DUEL.menu.is_open) {
                Menu_Cursor &= 0xff00;
                CALL(Pointer_HideAction);
            } else {
                CALL(Menu_Step);
            }
        } else {
            CALL(Menu_Step);
        }
        if ((GAME_VAR(uint8_t, ADDR(Menu_State)) & 2) == 0)
            return 0;
        Triggered_AddStep(1);
        return 0;
    case 0xb: {     /* carry out what was picked in the menu */
        if (DUEL.menu.action == MENU_VIEW_PILE) {
            uint32_t pile = Menu_Place;
            CALL(CardViews_FlashPile, pile >> 8 & 1, pile >> 9);
            pile = Menu_Place;
            CALL(Selection_Open, pile >> 8 & 1, (pile >> 9) - PLACE_HAND, 0xffffffff, pile >> 9);
            Menu_State &= 0xfffd;   /* nothing picked */
            Triggered_StepBack();
            return 0;
        }
        uint32_t pick = Menu_Place;
        uint32_t place = pick >> 9;
        if (place == PLACE_MONSTER || place == PLACE_SPELL) {
            uint32_t menu_index = GAME_VAR(uint32_t, ADDR(Menu_Index));
            DUEL.menu.is_picked = 0;
            uint32_t player = (pick >> 8) & 1;
            uint32_t spot = (menu_index & 0xff) + place;
            uint32_t face_up = PLACE_OF(player, spot)->face_up;
            if (!face_up) {
                CALL(Event_Post, ((pick & 0xff01) << 7) | EVENT_USE_SET_CARD,
                     (menu_index & 0xff) + (pick >> 9), 0, 0);
                menu_index = GAME_VAR(uint32_t, ADDR(Menu_Index));
                pick = Menu_Place;
            }
            spot = (menu_index & 0xff) + (pick >> 9);
            player = (pick >> 8) & 1;
            /* the first four bytes of an Effect: the card, then its player and place */
            uint32_t effect = ((pick & 0xff00) << 2 | face_up) << 0x15 | (spot << 16 & 0x1f0000) | Menu_Card;
            uint32_t card = PLACE_OF(player, spot)->card.word;
            uint32_t serial = (card >> 12 & 1) + (card >> 24 & 0x7f) * 2;
            CALL(Effect_QueueInResponse, effect, serial, 0);
        } else if (place == PLACE_HAND) {
            CALL(Menu_DoActivate, 1, 0, &CHAIN_STATE.trigger_answer);
            if (DUEL.menu.is_picked)
                return 0;
        } else if (place == PLACE_DECK || place == PLACE_GRAVE) {
            CALL(Menu_DoSearchCard, 0, pick >> 8 & 1, place);
        }
        Chain_AskState = (uint16_t)((ASK_STATE & 0xdfff) | 0x4000);     /* used a card, done asking */
        return 1;
    }
    case 0x14: {    /* send what happened to the other computer */
        message[0] = (uint8_t)(Trigger_Count & 0x7f);
        uint32_t count = CHAIN_STATE.trigger_count;
        uint32_t size = 1;
        for (uint32_t i = 0; i < count; i++) {
            message[size++] = CHAIN_STATE.trigger_kinds[i];
            *(uint32_t *)(message + size) = CHAIN_STATE.trigger_places[i];
            size += 4;
        }
        CALL(Net_Send, 0xf059, message, size);
        CALL(Net_Send, 0xf051, 0, 0);
        Chain_AskState &= 0xbfff;   /* was_used = 0 */
        Pending_Questions &= 0xfffffbff;
        Triggered_AddStep(1);
        return 0;
    }
    case 0x15:      /* wait for the answer */
        if ((Pending_Questions & 0x400) == 0)
            return 0;
        if (CHAIN_STATE.was_used)
            goto finish;
        goto next_player;
    case 0x32: {    /* asked_player = the other one, and stop if that is the turn player's again */
        uint32_t next = (ASK_STATE >> 0xb & 1) + 1;
        Chain_AskState ^= (uint16_t)(((next * 31) << 0xb ^ ASK_STATE) & 0x800);
        uint32_t state = ASK_STATE;
        if ((uint16_t)((state >> 1 & 0x800) ^ (state & 0x800)) != 0) {
            Chain_AskState &= 0xf81f;   /* ask_triggered_step = 0 */
            return 0;
        }
        CHAIN_STATE.trigger_count = 0;
        goto finish;
    }
    default:
        return 1;
    }
next_player:
    Triggered_SetStep(0x32);
    return 0;
finish:
    Chain_AskState &= 0xdfff;   /* is_asking = 0 */
    return 1;
}

/* something happened that cards may answer to */
GAME_FN(0x598590, CDECLCALL, void, Trigger_Post, (uint32_t player, uint32_t kind, uint32_t places)) {
    uint8_t flags = Duel_Phase;
    if ((flags & 0x10) && ((((uint8_t)~Duel_Seats) ^ flags) & 1) == 0) {
        uint16_t packet[4];
        packet[1] = (uint16_t)kind;
        packet[2] = (uint16_t)places;
        packet[0] = (uint16_t)player;
        packet[3] = (uint16_t)(places >> 16);
        CALL(Net_Send, 0xf057, (uint32_t)(uintptr_t)packet, 8);
        return;
    }
    {
        uint32_t state = Trigger_State;
        if (state & 0x8000)
            return;
        if ((state & 0xff) == 0) {
            state &= 0x81ff;
            state |= 0x100;
            Trigger_Kinds = (uint8_t)kind;
            GAME_VAR(uint16_t, ADDR(Trigger_State)) = (uint16_t)state;
            Trigger_Places = places;
        } else {
            uint32_t idx;
            if ((uint16_t)(state & 0x7f00) > 0xf00)
                idx = 0xf;
            else
                idx = (state >> 8) & 0x7f;
            GAME_VAR(uint8_t, ADDR(Trigger_Kinds) + idx) = (uint8_t)kind;
            GAME_VAR(uint32_t, ADDR(Trigger_Places) + idx * 4) = places;
            uint32_t old = Trigger_State;
            uint32_t changed = (((old & 0xff00) + 0x100) ^ old) & 0x7f00;
            GAME_VAR(uint16_t, ADDR(Trigger_State)) =
                (uint16_t)(GAME_VAR(uint16_t, ADDR(Trigger_State)) ^ (uint16_t)changed);
        }
        uint32_t asker = player & 1;
        uint32_t kept = GAME_VAR(uint32_t, ADDR(Chain_AskState)) & 0xa01f;
        uint32_t ask_state = ((((asker | 2) << 1) | asker) << 11) | kept;
        Chain_AskState = (uint16_t)ask_state;
    }
}

/* asks for the target of a card's effect: a message, yes or no, picking it on the table, and then the effect on it. 1 when it's over */
#define TARGET_STEP Chain_AskStep               /* 0x80: with a card */
#define TARGET_CARD ((uint8_t *)ADDR(Chain_AnswerCard))       /* like the cards whose effect is running */
#define MENU Menu_State
#define WHERE Menu_Place
#define INDEX GAME_VAR(uint8_t, ADDR(Menu_Index))
#define STEP_BY(n) (TARGET_STEP = (TARGET_STEP & ~0x7f) | ((TARGET_STEP + (n)) & 0x7f))

/* asks whether to chain a card to the one just played, lets the player pick it and puts it on the chain. 1 when it's over */
GAME_FN(0x5986a0, CDECLCALL, uint32_t, Chain_Ask, (void))
{
    char line[0x100];
    uint32_t with_card = TARGET_STEP & 0x80, cursor_player, cursor_place, cursor_index, player, place;
    uint16_t *card = with_card ? (uint16_t *)ADDR(Chain_AnsweredCard) : 0, id;
    switch (TARGET_STEP & 0x7f) {
    case 0:
        if (with_card) {
            uint32_t text = TYPE(*card) < TYPE_TRAP ? 7 : 8;
            id = *card;
            CALL(Format_ExpandString, line, text, CALL(Card_Name, id), id);
        } else CALL(Chain_DescribeTrigger, line);
        SHOW(line);
        CALL(Dialog_SetKind, 1, 0, line);
        break;
    case 1:
        if (!ANSWER) { CALL(Net_SendWords, 0xf055, 0, 0, 0); return 1; }
        MENU &= ~3;
        break;
    case 2:
        if (!CALL(Cursor_IsOnCard) || GAME_VAR(uint8_t, ADDR(Input_Pressed)) & 2) {
            MENU &= ~1;
            Menu_Cursor &= 0xff00;
            CALL(Pointer_HideAction);
            if (CANCELLED) TARGET_STEP &= 0xff80;
            return 0;
        }
        if (!CALL(Cursor_HasMoved) && MENU & 1) CALL(Menu_Step);
        else {
            cursor_player = Cursor_Player;
            cursor_place = Cursor_Place;
            cursor_index = Cursor_Index;
            uint16_t clicked = CALL(Cursor_GetCard);
            if (cursor_place >= PLACE_FUSION && cursor_place <= PLACE_BANISHED
                || (!cursor_place || cursor_place == PLACE_SPELL || cursor_place == PLACE_FIELD
                    || cursor_place == PLACE_HAND) && clicked && (uint16_t)CALL(Cursor_GetCard)) {
                Menu_Cursor &= 0xff00;
                uint16_t can = TARGET_STEP & 0x80
                    ? CALL(Chain_GetActions, card, cursor_player, cursor_place, cursor_index)
                    : CALL(Chain_CardActions, TARGET_CARD, cursor_player, cursor_place, cursor_index);
                Menu_Actions = can;
                MENU = (MENU & ~1) | (can != 0);
            }
            CALL(Cursor_Remember);
            if (MENU & 1) CALL(Menu_Step);
            else { Menu_Cursor &= 0xff00; CALL(Pointer_HideAction); }
        }
        if (!(MENU & 2)) return 0;
        break;
    case 3:
        if ((MENU & 0x78) == (MENU_VIEW_PILE << 3)) {
            player = WHERE >> 8 & 1, place = WHERE >> 9;
            CALL(CardViews_FlashPile, player, place);
            CALL(Selection_Open, WHERE >> 8 & 1, (WHERE >> 9) - 11, -1, WHERE >> 9, player, place);
            MENU &= ~2;
            STEP_BY(-1);
            return 0;
        }
        MENU &= ~2;
        if (with_card) CALL(Event_Post, (WHERE & 0xff00) << 7 | EVENT_CHAIN_VOICE, 0, 0, 0);
        CALL(MemZero, TARGET_CARD, 0x14);
        EFFECT_AT(TARGET_CARD) = (EFFECT_AT(TARGET_CARD) & ~0x3f) | (WHERE >> 8 & 1) | (((WHERE >> 9) + INDEX) & 0x1f) << 1;
        uint8_t *picked = PLACE(EFFECT_AT(TARGET_CARD), EFFECT_AT(TARGET_CARD) >> 1 & 0x1f);
        EFFECT_ID(TARGET_CARD) = ID(picked);
        EFFECT_AT(TARGET_CARD) = (EFFECT_AT(TARGET_CARD) & ~0x3000) | 0x1000;
        FIELD(uint16_t, TARGET_CARD, 4) = (FIELD(uint16_t, TARGET_CARD, 4) & ~0x1fe0) | SERIAL(CARD(picked)) << 5;
        place = INDEX + (WHERE >> 9);
        if (!(PLACE(WHERE >> 8, place)[6] & 2)) {
            EFFECT_AT(TARGET_CARD) &= ~0x3000;
            CALL(Event_Post, (WHERE & 0xff01) << 7 | EVENT_USE_SET_CARD, place, 0, 0);
        }
        break;
    case 4:
        CALL(Chain_SendAnswer, TARGET_CARD, card, 0);
        /* the answer is sent, the question is over */
    default:
        return 1;
    }
    STEP_BY(1);
    return 0;
}

/* What the menu may offer for a card: use it where it lies, or look into one of the piles */
GAME_FN(0x5baa00, CDECLCALL, uint32_t, Chain_GetActions, (uint32_t card, uint32_t player, uint32_t place, uint32_t index)) {
    uint32_t res;
    switch (place) {
    case PLACE_MONSTER:
    case PLACE_SPELL:
        res = CALL(Chain_CanUseAt, card, SEATS.viewer, player, place + index);
        if (res != 0)
            return (res & 0xffff0000) | (1 << MENU_ACTIVATE);
        return 0;
    case PLACE_HAND:
        res = CALL(Chain_CanUseInHand, card, player, index);
        if (res != 0)
            return (res & 0xffff0000) | (1 << MENU_ACTIVATE);
        return 0;
    case PLACE_FUSION:
    case PLACE_DECK:
    case PLACE_GRAVE:
    case PLACE_BANISHED:
        return CALL(Menu_CanViewPile, player, place);
    default:
        return place & 0xffff0000;
    }
}

/* the step counter of this question is the low 5 bits of Chain_AskState, the rest are flags */
#define STEP_BITS 0x1f

static void AskStep_Next(void) {
    uint32_t state = Chain_AskState;
    Chain_AskState ^= (uint16_t)(((state + 1) ^ state) & STEP_BITS);
}

static void AskStep_Back(void) {
    uint32_t state = Chain_AskState;
    Chain_AskState ^= (uint16_t)(((state - 1) ^ state) & STEP_BITS);
}

static void AskStep_Set(uint32_t step) {
    Chain_AskState = (uint16_t)((Chain_AskState & ~STEP_BITS) | step);
}

/* a card was used and nothing is being asked any more */
static void AskStep_Done(void) {
    Chain_AskState = (uint16_t)((Chain_AskState & 0xdfffu) | 0x4000u);
}

/* asks a player whether to answer a card, and lets them pick the card to chain */
GAME_FN(0x5baab0, CDECLCALL, uint32_t, Chain_AskPlayer, (Effect *effect, uint32_t player)) {
    char text[256];
    uint32_t step = Chain_AskState & STEP_BITS;

    if (step > 21)
        return 1;

    switch (step) {
    case 0:
        AskStep_Next();
        /* fallthrough */
    case 1: {
        uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        if ((((seats >> 1) & 3) >> (player & 31)) & 1) {
            if (CALL(Cpu_PickChain, player, effect) != 0) {
                AskStep_Set(11);
                return 0;
            }
            return 1;
        }

        uint32_t asker = seats;
        if (DUEL.phase.over_net) {
            uint32_t other = ~seats & 1;
            if (player == other) {
                AskStep_Set(20);
                return 0;
            }
            asker = other;
        }

        uint32_t type = CALL(Card_Type, (asker & 0xffff0000) | effect->id);
        if ((uint16_t)type < TYPE_TRAP) {
            uint32_t id = (type & 0xffff0000) | effect->id;
            uint32_t name = CALL(Card_Name, id);
            CALL(Format_ExpandString, text, 7, name, id);
            CALL(Dialog_SetText, text);
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        } else {
            uint32_t id = effect->id;
            uint32_t name = CALL(Card_Name, id);
            CALL(Format_ExpandString, text, 8, name, id);
            CALL(Dialog_SetText, text);
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        }

        AskStep_Next();
        return 0;
    }
    case 2:
        if (Dialog_Answer != 0) {
            DUEL.menu.is_open = 0;
            DUEL.menu.is_picked = 0;
            AskStep_Set(10);
            return 0;
        }
        return 1;
    case 10: {
        uint32_t on_card = CALL(Cursor_IsOnCard);
        if (on_card == 0 || (Input_Pressed & INPUT_CANCEL_KEY) != 0) {
            Menu_State &= 0xfffe;
            Menu_Cursor &= 0xff00;
            CALL(Pointer_HideAction);

            if (Input_Pressed & (INPUT_CANCEL_KEY | INPUT_RIGHT_CLICK))
                AskStep_Set(1);
            return 0;
        }

        if (CALL(Cursor_HasMoved) == 0 && DUEL.menu.is_open) {
            CALL(Menu_Step);
            if (DUEL.menu.is_picked)
                AskStep_Next();
            return 0;
        }

        uint32_t cursor_place = Cursor_Place;
        uint32_t cursor_player = Cursor_Player;
        uint32_t cursor_index = Cursor_Index;
        int show_menu = 0;
        if (cursor_place <= PLACE_BANISHED) {
            if (cursor_place == PLACE_MONSTER || cursor_place == PLACE_SPELL || cursor_place == PLACE_FIELD
                || cursor_place == PLACE_HAND) {
                uint32_t card = CALL(Cursor_GetCard);
                if ((uint16_t)card != 0 && CALL(Cursor_IsOnCard) != 0)
                    show_menu = 1;
            } else if (cursor_place >= PLACE_FUSION && cursor_place <= PLACE_BANISHED) {
                show_menu = 1;
            }
        }

        if (show_menu) {
            Menu_Cursor &= 0xff00;
            uint32_t actions = CALL(Chain_GetActions, effect, cursor_player, cursor_place, cursor_index);
            DUEL.menu.actions = (uint16_t)actions;
            DUEL.menu.is_open = (uint16_t)actions != 0;
        }

        CALL(Cursor_Remember);

        if (!DUEL.menu.is_open) {
            Menu_Cursor &= 0xff00;
            CALL(Pointer_HideAction);
        } else {
            CALL(Menu_Step);
        }

        if (DUEL.menu.is_picked)
            AskStep_Next();
        return 0;
    }
    case 11: {
        if (DUEL.menu.action == MENU_VIEW_PILE) {
            uint32_t at = Menu_Place;
            CALL(CardViews_FlashPile, (at >> 8) & 1, at >> 9);

            at = Menu_Place;
            uint32_t pile = at >> 9;
            CALL(Selection_Open, (at >> 8) & 1, pile - PLACE_HAND, 0xffffffff, pile);

            DUEL.menu.is_picked = 0;
            AskStep_Back();
            return 0;
        }

        uint32_t at = Menu_Place;
        uint32_t place = at >> 9;
        if (place == PLACE_MONSTER || place == PLACE_SPELL) {
            uint32_t index = GAME_VAR(uint32_t, ADDR(Menu_Index));
            uint32_t face_up;
            DUEL.menu.is_picked = 0;
            if (!PLACE_OF(at >> 8, (index & 0xff) + place)->face_up) {
                face_up = 0;
                uint32_t event_place = (index & 0xffff0000) | (at >> 9);
                uint32_t number = ((at & 0xff01) << 7) | EVENT_USE_SET_CARD;
                CALL(Event_Post, number, (index & 0xff) + event_place, 0, 0);
            } else {
                face_up = 1;
            }

            index = GAME_VAR(uint32_t, ADDR(Menu_Index));
            at = Menu_Place;
            uint32_t desc = ((((at & 0xff00) << 2) | face_up) << 21)
                | ((((index & 0xff) + (at >> 9)) << 16) & 0x1f0000)
                | (uint32_t)Menu_Card;
            uint32_t serial = GAME_VAR(uint8_t, ADDR(Menu_Serial));
            CALL(Chain_AddInResponse, desc, serial, effect, 0);

            AskStep_Done();
            return 1;
        }

        if (place == PLACE_HAND) {
            CALL(Menu_DoActivate, 1, 1, effect);
            if (DUEL.menu.is_picked)
                return 0;
        }
        AskStep_Done();
        return 1;
    }
    case 20:
        CALL(Net_Send, NET_ASK_CHAIN, effect, sizeof(Effect));
        uint32_t pending = Pending_Questions;
        Chain_AskState = (uint16_t)(Chain_AskState & 0xbfffu);       /* was_used = 0 */
        Pending_Questions = pending & 0xfffffbff;      /* NET.chain_answered */
        AskStep_Next();
        return 0;
    case 21:
        return NET.chain_answered;
    default:
        return 1;
    }
}
