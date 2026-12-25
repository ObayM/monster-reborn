#include "../decomp.h"

#define ST32 GAME_VAR(uint32_t, Chain_AskState)
#define ST16 GAME_VAR(uint16_t, Chain_AskState)

/* asks whether to use an effect that was just set off */
GAME_FN(0x597e90, CDECLCALL, uint32_t, Chain_AskTriggered, (void)) {
    uint8_t buf[0x104];
    uint32_t v, r, t;

    v = (ST32 >> 5) & 0x3f;
    switch (v) {
    case 0:
        if (CALL(Duel_CheckWin) != 0) return 1;
        ST16 &= 0xbfff;
        CALL(MemZero, 0xa55d00, 0x14);
        t = (uint32_t)(GAME_VAR(uint16_t, 0xa55d02) & 0xfffe);
        GAME_VAR(uint16_t, 0xa55d02) = (uint16_t)(((ST32 >> 0xb) & 1u) | t);
        r = CALL(Chain_ShouldAsk, (ST32 >> 0xb) & 1u);
        if (r == 0) goto set640;
        t = ST32;
        ST16 ^= (uint16_t)((((t & 0xffe0u) + 0x20u) ^ t) & 0x7e0u);
        goto case1;
    case 1:
    case1: {
        uint32_t edx = ST32;
        uint32_t esi = (edx >> 0xb) & 1u;
        uint32_t a54e5c = GAME_VAR(uint32_t, Duel_Seats);
        uint16_t bx = (uint16_t)(((a54e5c & 0xffu) >> 1) & 3u);
        if (((bx >> (esi & 15u)) & 1u) != 0) {
            r = CALL(Cpu_PickTriggered, (ST32 >> 0xb) & 1u);
            if (r != 0) {
                ST16 = (uint16_t)((ST32 & 0xf97fu) | 0x160u);
                return 0;
            }
            ST16 = (uint16_t)((ST32 & 0xfe5fu) | 0x640u);
            return 0;
        }
        if ((GAME_VAR(uint8_t, Duel_Phase) & 0x10u) != 0 &&
            (uint16_t)esi == (uint16_t)((~a54e5c) & 1u)) {
            ST16 = (uint16_t)((edx & 0xfa9fu) | 0x280u);
            return 0;
        }
        CALL(Chain_DescribeTrigger, (uint32_t)(uintptr_t)buf);
        CALL(Dialog_SetText, (uint32_t)(uintptr_t)buf);
        CALL(Dialog_SetKind, 1, 0);
        t = ST32;
        ST16 ^= (uint16_t)((((t & 0xffe0u) + 0x20u) ^ t) & 0x7e0u);
        return 0;
    }
    case 2:
        if (GAME_VAR(uint16_t, Dialog_Answer) == 0) goto set640;
        GAME_VAR(uint16_t, Menu_State) &= 0xfffc;
        ST16 = (uint16_t)((ST32 & 0xf95fu) | 0x140u);
        return 0;
    case 10:
        r = CALL(Cursor_IsOnCard);
        if (r == 0 || (GAME_VAR(uint8_t, Input_Pressed) & 2u) != 0) {
            GAME_VAR(uint16_t, Menu_State) &= 0xfffe;
            GAME_VAR(uint16_t, Menu_Cursor) &= 0xff00;
            CALL(Pointer_HideAction);
            if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) == 0) return 0;
            ST16 = (uint16_t)((ST32 & 0xf83fu) | 0x20u);
            return 0;
        }
        r = CALL(Cursor_HasMoved);
        if (r != 0 || (GAME_VAR(uint8_t, Menu_State) & 1u) == 0) {
            uint32_t esi = GAME_VAR(uint32_t, Cursor_Place);
            uint32_t edi = GAME_VAR(uint32_t, Cursor_Player);
            uint32_t ebp = GAME_VAR(uint32_t, Cursor_Index);
            int body = 0;
            switch (esi) {
            case 0: case 5: case 10: case 0xb:
                if ((uint16_t)CALL(Cursor_GetCard) != 0 && CALL(Cursor_IsOnCard) != 0) body = 1;
                break;
            case 0xc: case 0xd: case 0xe: case 0xf:
                body = 1;
                break;
            default:
                break;
            }
            if (body) {
                uint16_t ax;
                GAME_VAR(uint16_t, Menu_Cursor) &= 0xff00;
                ax = (uint16_t)CALL(Chain_CardActions, 0xa55d00, edi, esi, ebp);
                GAME_VAR(uint16_t, Menu_Actions) = ax;
                t = (((ax != 0) ? 1u : 0u) ^ (uint32_t)GAME_VAR(uint8_t, Menu_State)) & 1u;
                GAME_VAR(uint16_t, Menu_State) ^= (uint16_t)t;
            }
            CALL(Cursor_Remember);
            if ((GAME_VAR(uint8_t, Menu_State) & 1u) == 0) {
                GAME_VAR(uint16_t, Menu_Cursor) &= 0xff00;
                CALL(Pointer_HideAction);
            } else {
                CALL(Menu_Step);
            }
        } else {
            CALL(Menu_Step);
        }
        if ((GAME_VAR(uint8_t, Menu_State) & 2u) == 0) return 0;
        t = ST32;
        ST16 ^= (uint16_t)((((t & 0xffe0u) + 0x20u) ^ t) & 0x7e0u);
        return 0;
    case 0xb: {
        uint32_t bp, edi;
        if ((GAME_VAR(uint8_t, Menu_State) & 0x78u) == 0x60u) {
            uint32_t ax = GAME_VAR(uint16_t, Menu_Place);
            CALL(sub_41cea0, (ax >> 8) & 1u, ax >> 9);
            ax = GAME_VAR(uint16_t, Menu_Place);
            CALL(Selection_Open, (ax >> 8) & 1u, (ax >> 9) - 0xbu, 0xffffffffu, ax >> 9);
            GAME_VAR(uint16_t, Menu_State) &= 0xfffd;
            t = ST32;
            ST16 ^= (uint16_t)(((((t & 0xffe0u) - 1u)) ^ t) & 0x7e0u);
            return 0;
        }
        bp = GAME_VAR(uint16_t, Menu_Place);
        edi = bp >> 9;
        if (edi == 0 || edi == 5) {
            uint32_t edx = GAME_VAR(uint32_t, Menu_Index);
            uint32_t side, idx, flag, a1, a2, tv;
            GAME_VAR(uint16_t, Menu_State) &= 0xfffd;
            side = (bp >> 8) & 1u;
            idx = (edx & 0xffu) + edi;
            flag = (GAME_VAR(uint8_t, Place_Flags + idx * 0x90 + side * 0xd44) & 2u) ? 1u : 0u;
            if (!flag) {
                CALL(Event_Post, ((bp & 0xff01u) << 7) | 0x91u,
                           (edx & 0xffu) + (bp >> 9), 0, 0);
                edx = GAME_VAR(uint32_t, Menu_Index);
                bp = GAME_VAR(uint16_t, Menu_Place);
            }
            idx = (edx & 0xffu) + (bp >> 9);
            side = (bp >> 8) & 1u;
            a1 = ((((bp & 0xff00u) << 2) | flag) << 0x15) |
                 ((idx << 16) & 0x1f0000u) |
                 (uint32_t)GAME_VAR(uint16_t, Menu_Card);
            tv = GAME_VAR(uint32_t, Place_Card + idx * 0x90 + side * 0xd44);
            a2 = ((tv >> 0xcu) & 1u) + ((tv >> 0x18) & 0x7fu) * 2u;
            CALL(Effect_QueueInResponse, a1, a2, 0);
        } else if (edi == 0xb) {
            CALL(Menu_DoActivate, 1, 0, 0xa55d00);
            if ((GAME_VAR(uint8_t, Menu_State) & 2u) != 0) return 0;
        } else if (edi == 0xdu || edi == 0xeu) {
            CALL(Menu_DoSearchCard, 0, (bp >> 8) & 1u, edi);
        }
        ST16 = (uint16_t)((ST32 & 0xdfffu) | 0x4000u);
        return 1;
    }
    case 0x14: {
        uint32_t n, i, p;
        buf[0] = (uint8_t)(GAME_VAR(uint8_t, 0xa55c95) & 0x7fu);
        n = (GAME_VAR(uint32_t, Trigger_State) >> 8) & 0x7fu;
        p = 1;
        for (i = 0; i < n; i++) {
            buf[p] = GAME_VAR(uint8_t, Trigger_Kinds + i);
            p++;
            *(uint32_t *)(buf + p) = GAME_VAR(uint32_t, Trigger_Places + i * 4);
            p += 4;
        }
        CALL(Net_Send, 0xf059, (uint32_t)(uintptr_t)buf, p);
        CALL(Net_Send, 0xf051, 0, 0);
        ST16 &= 0xbfff;
        GAME_VAR(uint32_t, Pending_Questions) &= 0xfffffbffu;
        t = ST32;
        ST16 ^= (uint16_t)((((t & 0xffe0u) + 0x20u) ^ t) & 0x7e0u);
        return 0;
    }
    case 0x15:
        if ((GAME_VAR(uint32_t, Pending_Questions) & 0x400u) == 0) return 0;
        if ((ST32 & 0x4000u) != 0) goto ret1_dfff;
        goto set640;
    case 0x32: {
        uint32_t e, d;
        e = ((ST32 >> 0xb) & 1u) + 1u;
        t = ((e * 31u) << 0xb) ^ ST32;
        ST16 ^= (uint16_t)(t & 0x800u);
        d = ST32;
        if ((uint16_t)(((d >> 1) & 0x800u) ^ (d & 0x800u)) != 0) {
            ST16 &= 0xf81f;
            return 0;
        }
        GAME_VAR(uint16_t, Trigger_State) &= 0x80ff;
        goto ret1_dfff;
    }
    default:
        return 1;
    }
set640:
    ST16 = (uint16_t)((ST32 & 0xfe5fu) | 0x640u);
    return 0;
ret1_dfff:
    ST16 &= 0xdfff;
    return 1;
}
