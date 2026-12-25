#include "../types/chain.h"
#include "../types/events.h"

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
