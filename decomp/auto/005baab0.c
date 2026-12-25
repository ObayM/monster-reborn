#include "../decomp.h"

static void StateStep_inc_5baab0(void) {
    uint32_t v = (uint32_t)Chain_AskState;
    uint16_t m = (uint16_t)(((v + 1u) ^ v) & 0x1fu);
    uint16_t s = Chain_AskState;
    Chain_AskState = (uint16_t)(s ^ m);
}

static void StateStep_dec_5baab0(void) {
    uint32_t v = (uint32_t)Chain_AskState;
    uint16_t m = (uint16_t)(((v - 1u) ^ v) & 0x1fu);
    uint16_t s = Chain_AskState;
    Chain_AskState = (uint16_t)(s ^ m);
}

GAME_FN(0x5baab0, CDECLCALL, uint32_t, Chain_AskPlayer, (uint16_t *param_1, uint32_t param_2)) {
    uint8_t buf[256];
    uint32_t state = (uint32_t)Chain_AskState;
    uint32_t cs = state & 0x1fu;

    if (cs > 0x15u)
        return 1u;

    switch (cs) {
    case 0:
        StateStep_inc_5baab0();
        /* fallthrough */
    case 1: {
        uint32_t d = GAME_VAR(uint32_t, ADDR(Duel_Seats));
        uint32_t bit = (((d >> 1) & 3u) >> (param_2 & 0x1fu)) & 1u;

        if (bit != 0) {
            if (CALL(Cpu_PickChain, param_2, (uint32_t)param_1) != 0) {
                uint16_t s = Chain_AskState;
                s = (uint16_t)((s & 0xffebu) | 0x0bu);
                Chain_AskState = s;
                return 0;
            }
            return 1;
        } else {
            uint32_t edx = d;

            if ((Duel_Phase & 0x10u) != 0) {
                uint32_t t = (~d) & 1u;
                if (param_2 == t) {
                    uint16_t s = Chain_AskState;
                    s = (uint16_t)((s & 0xfff4u) | 0x14u);
                    Chain_AskState = s;
                    return 0;
                }
                edx = t;
            }

            {
                uint16_t w1 = *param_1;
                uint32_t arg0 = (edx & 0xffff0000u) | (uint32_t)w1;
                uint32_t r1 = CALL(Card_Type, arg0);

                if ((uint16_t)r1 < 0x15u) {
                    uint32_t v = (r1 & 0xffff0000u) | (uint32_t)(*param_1);
                    uint32_t r2 = CALL(Card_Name, v);
                    CALL(Format_ExpandString, (uint32_t)buf, 7u, r2, v);
                    CALL(Dialog_SetText, (uint32_t)buf);
                    CALL(Dialog_SetKind, 1u, 0u);
                } else {
                    uint32_t v = (uint32_t)(*param_1);
                    uint32_t r2 = CALL(Card_Name, v);
                    CALL(Format_ExpandString, (uint32_t)buf, 8u, r2, v);
                    CALL(Dialog_SetText, (uint32_t)buf);
                    CALL(Dialog_SetKind, 1u, 0u);
                }
            }

            StateStep_inc_5baab0();
            return 0;
        }
    }
    case 2: {
        if (Dialog_Answer != 0) {
            uint16_t t4 = Menu_State;
            t4 = (uint16_t)(t4 & 0xfffcu);
            Menu_State = t4;

            uint16_t s = Chain_AskState;
            s = (uint16_t)((s & 0xffeau) | 0x0au);
            Chain_AskState = s;
            return 0;
        }
        return 1;
    }
    case 10: {
        uint32_t r = CALL(Cursor_IsOnCard);
        if (r == 0 || (GAME_VAR(uint8_t, ADDR(Input_Pressed)) & 2u) != 0) {
            uint16_t t4 = Menu_State;
            t4 = (uint16_t)(t4 & 0xfffeu);
            Menu_State = t4;

            uint16_t t8 = Menu_Cursor;
            t8 = (uint16_t)(t8 & 0xff00u);
            Menu_Cursor = t8;

            CALL(Pointer_HideAction);

            if ((Input_Pressed & 0x102u) != 0) {
                uint16_t s = Chain_AskState;
                s = (uint16_t)((s & 0xffe1u) | 0x01u);
                Chain_AskState = s;
            }
            return 0;
        }

        if (CALL(Cursor_HasMoved) == 0 && (GAME_VAR(uint8_t, ADDR(Menu_State)) & 1u) != 0) {
            CALL(Menu_Step);
            if ((GAME_VAR(uint8_t, ADDR(Menu_State)) & 2u) != 0)
                StateStep_inc_5baab0();
            return 0;
        }

        {
            uint32_t esi = Cursor_Place;
            uint32_t edi = Cursor_Player;
            uint32_t ebp = Cursor_Index;
            int do77 = 0;

            if (esi <= 0xfu) {
                if (esi == 0 || esi == 5 || esi == 10 || esi == 11) {
                    uint32_t a = CALL(Cursor_GetCard);
                    if ((uint16_t)a != 0 && CALL(Cursor_IsOnCard) != 0)
                        do77 = 1;
                } else if (esi >= 12u && esi <= 15u) {
                    do77 = 1;
                }
            }

            if (do77) {
                uint16_t t8 = Menu_Cursor;
                t8 = (uint16_t)(t8 & 0xff00u);
                Menu_Cursor = t8;

                uint32_t ax = CALL(Chain_GetActions, (uint32_t)param_1, edi, esi, ebp);
                Menu_Actions = (uint16_t)ax;

                uint32_t dd = ((((uint16_t)ax != 0) ? 1u : 0u) ^
                               (uint32_t)GAME_VAR(uint8_t, ADDR(Menu_State))) & 1u;
                uint16_t t4 = Menu_State;
                t4 = (uint16_t)(t4 ^ (uint16_t)dd);
                Menu_State = t4;
            }

            CALL(Cursor_Remember);

            if ((GAME_VAR(uint8_t, ADDR(Menu_State)) & 1u) == 0) {
                uint16_t t8 = Menu_Cursor;
                t8 = (uint16_t)(t8 & 0xff00u);
                Menu_Cursor = t8;
                CALL(Pointer_HideAction);
            } else {
                CALL(Menu_Step);
            }

            if ((GAME_VAR(uint8_t, ADDR(Menu_State)) & 2u) != 0)
                StateStep_inc_5baab0();
            return 0;
        }
    }
    case 11: {
        uint8_t dl = (uint8_t)(GAME_VAR(uint8_t, ADDR(Menu_State)) & 0x78u);

        if (dl == 0x60u) {
            uint32_t w = (uint32_t)Menu_Place;
            CALL(CardViews_FlashPile, (w >> 8) & 1u, w >> 9);

            w = (uint32_t)Menu_Place;
            {
                uint32_t idx = w >> 9;
                CALL(Selection_Open, (w >> 8) & 1u, idx - 11u, 0xffffffffu, idx);
            }

            {
                uint16_t t4 = Menu_State;
                t4 = (uint16_t)(t4 & 0xfffdu);
                Menu_State = t4;
            }

            StateStep_dec_5baab0();
            return 0;
        } else {
            uint32_t w = (uint32_t)Menu_Place;
            uint32_t idx = w >> 9;

            if (idx == 0 || idx == 5) {
                uint32_t dword0c = GAME_VAR(uint32_t, ADDR(Menu_Index));
                uint32_t bvar8;

                {
                    uint16_t t4 = Menu_State;
                    t4 = (uint16_t)(t4 & 0xfffdu);
                    Menu_State = t4;
                }

                {
                    uint32_t ecx = (w >> 8) & 1u;
                    uint32_t eax = (dword0c & 0xffu) + idx;
                    uint32_t edi = (eax + eax * 8u) << 4;
                    uint32_t eax2 = ecx + ecx * 2u;
                    eax2 = eax2 + eax2 * 8u;
                    eax2 <<= 1;
                    eax2 -= ecx;
                    eax2 <<= 4;
                    eax2 += ecx;

                    uint8_t tbl = GAME_VAR(uint8_t, ADDR(Place_Flags) + edi + eax2 * 4u);

                    if ((tbl & 2u) == 0) {
                        bvar8 = 0;
                        {
                            uint32_t newedx = (dword0c & 0xffff0000u) | (w >> 9);
                            uint32_t ebx = ((w & 0xff01u) << 7) | 0x91u;
                            uint32_t ecx2 = (dword0c & 0xffu) + newedx;
                            CALL(Event_Post, ebx, ecx2, 0u, 0u);
                        }
                    } else {
                        bvar8 = 1;
                    }
                }

                dword0c = GAME_VAR(uint32_t, ADDR(Menu_Index));
                w = (uint32_t)Menu_Place;

                {
                    uint32_t eaxv = ((w & 0xff00u) << 2) | bvar8;
                    eaxv <<= 21;
                    uint32_t edxv = ((dword0c & 0xffu) + (w >> 9)) << 16;
                    edxv &= 0x1f0000u;
                    uint32_t arg1 = edxv | eaxv | (uint32_t)Menu_Card;
                    uint32_t arg2 = (uint32_t)GAME_VAR(uint8_t, ADDR(Menu_Serial));
                    CALL(Chain_AddInResponse, arg1, arg2, (uint32_t)param_1, 0u);
                }

                {
                    uint16_t s = Chain_AskState;
                    s = (uint16_t)((s & 0xdfffu) | 0x4000u);
                    Chain_AskState = s;
                }
                return 1;
            } else if (idx == 0xbu) {
                CALL(Menu_DoActivate, 1u, 1u, (uint32_t)param_1);
                if ((GAME_VAR(uint8_t, ADDR(Menu_State)) & 2u) != 0)
                    return 0;

                {
                    uint16_t s = Chain_AskState;
                    s = (uint16_t)((s & 0xdfffu) | 0x4000u);
                    Chain_AskState = s;
                }
                return 1;
            } else {
                uint16_t s = Chain_AskState;
                s = (uint16_t)((s & 0xdfffu) | 0x4000u);
                Chain_AskState = s;
                return 1;
            }
        }
    }
    case 20: {
        CALL(Net_Send, 0xf054u, (uint32_t)param_1, 0x14u);

        {
            uint32_t v = Pending_Questions;
            uint16_t s = Chain_AskState;
            s = (uint16_t)(s & 0xbfffu);
            Chain_AskState = s;
            v &= 0xfffffbffu;
            Pending_Questions = v;
        }

        StateStep_inc_5baab0();
        return 0;
    }
    case 21:
        return (Pending_Questions >> 10) & 1u;
    default:
        break;
    }
    return 1u;
}
