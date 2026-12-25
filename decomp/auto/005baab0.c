#include "../types/cursor.h"
#include "../types/net.h"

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
