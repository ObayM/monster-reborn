#include "../decomp.h"

#define ST32 GAME_VAR(uint32_t, ADDR(Chain_AskState))
#define ST16 Chain_AskState

/* asks whether to use an effect that was just set off */
GAME_FN(0x597e90, CDECLCALL, uint32_t, Chain_AskTriggered, (void)) {
    uint8_t buf[0x104];
    uint32_t step, result, state;

    step = (ST32 >> 5) & 0x3f;
    switch (step) {
    case 0:
        if (CALL(Duel_CheckWin) != 0) return 1;
        ST16 &= 0xbfff;
        CALL(MemZero, ADDR(Chain_TriggerAnswer), 0x14);
        state = (uint32_t)(Chain_TriggerAnswerFrom & 0xfffe);
        Chain_TriggerAnswerFrom = (uint16_t)(((ST32 >> 0xb) & 1u) | state);
        result = CALL(Chain_ShouldAsk, (ST32 >> 0xb) & 1u);
        if (result == 0) goto next_player;
        state = ST32;
        ST16 ^= (uint16_t)((((state & 0xffe0u) + 0x20u) ^ state) & 0x7e0u);
        goto describe;
    case 1:
    describe: {
        uint32_t asked, seats, computer;
        asked = (ST32 >> 0xb) & 1u;
        seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        computer = (uint16_t)(((seats & 0xffu) >> 1) & 3u);
        if (((computer >> (asked & 15u)) & 1u) != 0) {
            result = CALL(Cpu_PickTriggered, (ST32 >> 0xb) & 1u);
            if (result != 0) {
                ST16 = (uint16_t)((ST32 & 0xf97fu) | 0x160u);
                return 0;
            }
            ST16 = (uint16_t)((ST32 & 0xfe5fu) | 0x640u);
            return 0;
        }
        if ((Duel_Phase & 0x10u) != 0 &&
            (uint16_t)asked == (uint16_t)((~seats) & 1u)) {
            ST16 = (uint16_t)((ST32 & 0xfa9fu) | 0x280u);
            return 0;
        }
        CALL(Chain_DescribeTrigger, (uint32_t)(uintptr_t)buf);
        CALL(Dialog_SetText, (uint32_t)(uintptr_t)buf);
        CALL(Dialog_SetKind, 1, 0);
        state = ST32;
        ST16 ^= (uint16_t)((((state & 0xffe0u) + 0x20u) ^ state) & 0x7e0u);
        return 0;
    }
    case 2:
        if (Dialog_Answer == 0) goto next_player;
        Menu_State &= 0xfffc;
        ST16 = (uint16_t)((ST32 & 0xf95fu) | 0x140u);
        return 0;
    case 10:
        result = CALL(Cursor_IsOnCard);
        if (result == 0 || (GAME_VAR(uint8_t, ADDR(Input_Pressed)) & 2u) != 0) {
            Menu_State &= 0xfffe;
            Menu_Cursor &= 0xff00;
            CALL(Pointer_HideAction);
            if ((Input_Pressed & 0x102u) == 0) return 0;
            ST16 = (uint16_t)((ST32 & 0xf83fu) | 0x20u);
            return 0;
        }
        result = CALL(Cursor_HasMoved);
        if (result != 0 || (GAME_VAR(uint8_t, ADDR(Menu_State)) & 1u) == 0) {
            uint32_t place = Cursor_Place;
            uint32_t player = Cursor_Player;
            uint32_t index = Cursor_Index;
            int show_menu = 0;
            switch (place) {
            case 0: case 5: case 10: case 0xb:
                if ((uint16_t)CALL(Cursor_GetCard) != 0 && CALL(Cursor_IsOnCard) != 0) show_menu = 1;
                break;
            case 0xc: case 0xd: case 0xe: case 0xf:
                show_menu = 1;
                break;
            default:
                break;
            }
            if (show_menu) {
                uint16_t actions;
                Menu_Cursor &= 0xff00;
                actions = (uint16_t)CALL(Chain_CardActions, ADDR(Chain_TriggerAnswer), player, place, index);
                Menu_Actions = actions;
                state = (((actions != 0) ? 1u : 0u) ^ (uint32_t)GAME_VAR(uint8_t, ADDR(Menu_State))) & 1u;
                Menu_State ^= (uint16_t)state;
            }
            CALL(Cursor_Remember);
            if ((GAME_VAR(uint8_t, ADDR(Menu_State)) & 1u) == 0) {
                Menu_Cursor &= 0xff00;
                CALL(Pointer_HideAction);
            } else {
                CALL(Menu_Step);
            }
        } else {
            CALL(Menu_Step);
        }
        if ((GAME_VAR(uint8_t, ADDR(Menu_State)) & 2u) == 0) return 0;
        state = ST32;
        ST16 ^= (uint16_t)((((state & 0xffe0u) + 0x20u) ^ state) & 0x7e0u);
        return 0;
    case 0xb: {
        uint32_t pick, place, index, player, spot, face_up, effect, serial, card_word;
        if ((GAME_VAR(uint8_t, ADDR(Menu_State)) & 0x78u) == 0x60u) {
            uint32_t ax = Menu_Place;
            CALL(CardViews_FlashPile, (ax >> 8) & 1u, ax >> 9);
            ax = Menu_Place;
            CALL(Selection_Open, (ax >> 8) & 1u, (ax >> 9) - 0xbu, 0xffffffffu, ax >> 9);
            Menu_State &= 0xfffd;
            state = ST32;
            ST16 ^= (uint16_t)(((((state & 0xffe0u) - 1u)) ^ state) & 0x7e0u);
            return 0;
        }
        pick = Menu_Place;
        place = pick >> 9;
        if (place == 0 || place == 5) {
            uint32_t menu_index = GAME_VAR(uint32_t, ADDR(Menu_Index));
            Menu_State &= 0xfffd;
            player = (pick >> 8) & 1u;
            spot = (menu_index & 0xffu) + place;
            face_up = (GAME_VAR(uint8_t, ADDR(Place_Flags) + spot * 0x90 + player * 0xd44) & 2u) ? 1u : 0u;
            if (!face_up) {
                CALL(Event_Post, ((pick & 0xff01u) << 7) | 0x91u,
                           (menu_index & 0xffu) + (pick >> 9), 0, 0);
                menu_index = GAME_VAR(uint32_t, ADDR(Menu_Index));
                pick = Menu_Place;
            }
            spot = (menu_index & 0xffu) + (pick >> 9);
            player = (pick >> 8) & 1u;
            effect = ((((pick & 0xff00u) << 2) | face_up) << 0x15) |
                 ((spot << 16) & 0x1f0000u) |
                 (uint32_t)Menu_Card;
            card_word = GAME_VAR(uint32_t, ADDR(Place_Card) + spot * 0x90 + player * 0xd44);
            serial = ((card_word >> 0xcu) & 1u) + ((card_word >> 0x18) & 0x7fu) * 2u;
            CALL(Effect_QueueInResponse, effect, serial, 0);
        } else if (place == 0xb) {
            CALL(Menu_DoActivate, 1, 0, ADDR(Chain_TriggerAnswer));
            if ((GAME_VAR(uint8_t, ADDR(Menu_State)) & 2u) != 0) return 0;
        } else if (place == 0xdu || place == 0xeu) {
            CALL(Menu_DoSearchCard, 0, (pick >> 8) & 1u, place);
        }
        ST16 = (uint16_t)((ST32 & 0xdfffu) | 0x4000u);
        return 1;
    }
    case 0x14: {
        uint32_t count, i, size;
        buf[0] = (uint8_t)(Trigger_Count & 0x7fu);
        count = (Trigger_State >> 8) & 0x7fu;
        size = 1;
        for (i = 0; i < count; i++) {
            buf[size] = GAME_VAR(uint8_t, ADDR(Trigger_Kinds) + i);
            size++;
            *(uint32_t *)(buf + size) = GAME_VAR(uint32_t, ADDR(Trigger_Places) + i * 4);
            size += 4;
        }
        CALL(Net_Send, 0xf059, (uint32_t)(uintptr_t)buf, size);
        CALL(Net_Send, 0xf051, 0, 0);
        ST16 &= 0xbfff;
        Pending_Questions &= 0xfffffbffu;
        state = ST32;
        ST16 ^= (uint16_t)((((state & 0xffe0u) + 0x20u) ^ state) & 0x7e0u);
        return 0;
    }
    case 0x15:
        if ((Pending_Questions & 0x400u) == 0) return 0;
        if ((ST32 & 0x4000u) != 0) goto finish;
        goto next_player;
    case 0x32: {
        uint32_t next;
        next = ((ST32 >> 0xb) & 1u) + 1u;
        state = ((next * 31u) << 0xb) ^ ST32;
        ST16 ^= (uint16_t)(state & 0x800u);
        state = ST32;
        if ((uint16_t)(((state >> 1) & 0x800u) ^ (state & 0x800u)) != 0) {
            ST16 &= 0xf81f;
            return 0;
        }
        GAME_VAR(uint16_t, ADDR(Trigger_State)) &= 0x80ff;
        goto finish;
    }
    default:
        return 1;
    }
next_player:
    ST16 = (uint16_t)((ST32 & 0xfe5fu) | 0x640u);
    return 0;
finish:
    ST16 &= 0xdfff;
    return 1;
}
