#include "../decomp.h"

GAME_FN(0x5a1240, CDECLCALL, uint32_t, BattleStep_PickAttacker, (uint32_t param_1)) {
    uint32_t toggle;
    uint32_t state;

    toggle = ((uint32_t)GAME_VAR(uint16_t, Battle_State) ^ param_1) & 1u;
    state = GAME_VAR(uint32_t, Duel_PhaseStep) & 0xffu;
    GAME_VAR(uint16_t, Battle_State) ^= (uint16_t)toggle;

    if (state == 0) {
        CALL(Duel_ChangeFlag, 0, 0);
        CALL(Player_UpdateAttackers, 0xa55d64, param_1, 0, 0);
        {
            uint32_t edx = GAME_VAR(uint32_t, Duel_Seats) & 1u;
            GAME_VAR(uint16_t, Battle_State) &= 0xff9bu;
            if (param_1 == edx) {
                CALL(Cursor_Set, param_1, 0, 0);
            }
        }
        {
            uint32_t side = param_1 & 1u;
            uint16_t v = *(uint16_t *)(uintptr_t)(Player_Attackers + 0xd44u * side);
            CALL(Event_Post, 0x56, (uint32_t)v, 0, 0);
        }
        {
            uint32_t edx = GAME_VAR(uint32_t, Duel_PhaseStep);
            uint32_t bl = GAME_VAR(uint8_t, Duel_PhaseStep);
            edx = edx + 1u;
            edx = (edx & 0xffffff00u) | ((edx ^ bl) & 0xffu);
            edx &= 0xffu;
            GAME_VAR(uint16_t, Duel_PhaseStep) ^= (uint16_t)edx;
        }
        return 0;
    }
    if (state == 1) {
        uint32_t t = ((uint32_t)GAME_VAR(uint8_t, Duel_Seats) >> 1) & 3u;
        t = t >> (param_1 & 31u);
        if (t & 1u) {
            if (CALL(Cpu_PickAttacker, param_1) != 0) {
                uint32_t a = GAME_VAR(uint8_t, Cpu_Attack) & 0x70u;
                uint32_t c = GAME_VAR(uint16_t, Battle_State) & 0xf8e7u;
                GAME_VAR(uint16_t, Battle_State) = (uint16_t)(c | (a << 4));
                return 1;
            }
            {
                uint32_t v = GAME_VAR(uint8_t, Duel_Phase);
                GAME_VAR(uint16_t, Duel_PhaseStep) &= 0xff00u;
                v &= 0xffu;
                v |= 0x0c00u;
                GAME_VAR(uint16_t, Duel_Phase) = (uint16_t)v;
            }
            return 0;
        }
        {
            uint32_t esi = 0;
            uint32_t edi;
            int check45;
            if (CALL(Menu_RunAtCursor) != 0) return 0;
            edi = CALL(Phase_GetClicked);
            if ((int32_t)edi > 0) {
                if (CALL(Player_HasMark, param_1, 0x246) != 0) {
                    esi = 2;
                    check45 = 0;
                } else {
                    check45 = 1;
                }
            } else {
                check45 = 1;
            }
            if (check45) {
                if (edi == 4) {
                    CALL(Sound_PlayMenu, 1);
                    {
                        uint32_t e = GAME_VAR(uint32_t, Duel_PhaseStep) & 0xff0au;
                        GAME_VAR(uint16_t, Dialog_Answer) = 0;
                        e |= 0xau;
                        GAME_VAR(uint16_t, Duel_PhaseStep) = (uint16_t)e;
                    }
                    return 0;
                }
                if (edi == 5) {
                    CALL(Sound_PlayMenu, 1);
                    {
                        uint32_t e = GAME_VAR(uint32_t, Duel_PhaseStep) & 0xff0au;
                        GAME_VAR(uint16_t, Dialog_Answer) = 1;
                        e |= 0xau;
                        GAME_VAR(uint16_t, Duel_PhaseStep) = (uint16_t)e;
                    }
                    return 0;
                }
            }
            if (GAME_VAR(uint32_t, Input_Pressed) & 0x102u) {
                esi = CALL(Player_HasMark, param_1, 0x246) + 1u;
            }
            if (esi == 0) return 0;
            CALL(Dialog_SetText, 0xddu - (esi == 2 ? 1u : 0u));
            CALL(Dialog_SetKind, 3, 2);
            {
                uint32_t e = GAME_VAR(uint32_t, Duel_PhaseStep) & 0xff0au;
                e |= 0xau;
                GAME_VAR(uint16_t, Duel_PhaseStep) = (uint16_t)e;
            }
            return 0;
        }
    }
    if (state == 10) {
        if (GAME_VAR(uint16_t, Dialog_Answer) == 2) {
            uint16_t w = GAME_VAR(uint16_t, Duel_PhaseStep);
            GAME_VAR(uint16_t, Duel_PhaseStep) = (uint16_t)((w & 0xff01u) | 1u);
            return 0;
        }
        {
            uint32_t r = CALL(Player_HasMark, param_1, 0x246);
            uint32_t diff = (uint32_t)GAME_VAR(uint16_t, Dialog_Answer) - r;
            if (diff == 0xffffffffu) {
                uint32_t v = GAME_VAR(uint8_t, Duel_Phase);
                GAME_VAR(uint16_t, Duel_PhaseStep) &= 0xff00u;
                GAME_VAR(uint16_t, Duel_ListState) &= 0x7fffu;
                v &= 0xffu;
                v |= 0x0c00u;
                GAME_VAR(uint16_t, Duel_Phase) = (uint16_t)v;
                return 0;
            }
            if (diff == 0u) {
                uint32_t v = GAME_VAR(uint8_t, Duel_Phase);
                GAME_VAR(uint16_t, Duel_PhaseStep) &= 0xff00u;
                GAME_VAR(uint16_t, Duel_ListState) &= 0x7fffu;
                v &= 0xffu;
                v |= 0x0c00u;
                GAME_VAR(uint16_t, Duel_Phase) = (uint16_t)v;
                CALL(Player_DropMark, param_1, 0x246, 1);
                return 0;
            }
            if (diff == 1u) {
                uint32_t v = GAME_VAR(uint8_t, Duel_Phase);
                GAME_VAR(uint16_t, Duel_PhaseStep) &= 0xff00u;
                GAME_VAR(uint16_t, Duel_ListState) |= 0x8000u;
                v &= 0xffu;
                v |= 0x0c00u;
                GAME_VAR(uint16_t, Duel_Phase) = (uint16_t)v;
                return 0;
            }
            return 0;
        }
    }
    GAME_VAR(uint16_t, Battle_State) &= 0xff67u;
    {
        uint32_t v = ((uint32_t)GAME_VAR(uint16_t, Battle_State) >> 8) & 7u;
        CALL(sub_413af0, v);
    }
    return 1;
}
