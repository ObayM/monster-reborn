#include "../decomp.h"

/* state-machine step handling action/selection logic based on low byte of global state */
GAME_FN(0x595780, CDECLCALL, uint32_t, sub_595780, (uint32_t param_1, uint32_t param_2))
{
    uint32_t state = GAME_VAR(uint32_t, Ask_TargetStep);
    uint32_t uStack_104 = 0;
    uint32_t uVar2 = 0;
    uint32_t iVar3 = 0;
    uint32_t iVar4 = 0;
    uint32_t uVar6 = 0;
    uint32_t outer = 0;
    uint32_t ret2 = 0;
    uint32_t r = 0;
    uint32_t idx1 = 0;
    uint32_t idx2 = 0;
    uint32_t addr = 0;
    uint16_t val = 0;
    uint8_t *buf = 0;
    uint32_t g = 0;
    uint8_t b = 0;
    uint8_t diff = 0;

    switch (state & 0xff) {
    case 0:
        *(uint16_t *)(param_1 + 4) = (uint16_t)(*(uint16_t *)(param_1 + 4) & 0x1fff);
        iVar3 = CALL(Effect_CountTargets, param_1);
        if (iVar3 == 0) {
            return 0;
        }
        if ((((GAME_VAR(uint32_t, Duel_Seats) >> 1) & 3) >> (*(uint8_t *)(param_1 + 2) & 1) & 1) == 0) {
            CALL(Dialog_SetText, 0x8b);
        } else {
            iVar3 = CALL(Cpu_AskTarget, param_1, param_2, 0);
            if (iVar3 != 0) {
                GAME_VAR(uint32_t, Ask_TargetStep) =
                    (GAME_VAR(uint32_t, Ask_TargetStep) & 0xffffff02u) | 2u;
                return 0;
            }
        }
        goto LAB_inc;

    case 1:
        CALL(Hint_WrongTarget);
        iVar3 = CALL(Pick_ClickedOn, 0xff00ff);
        uVar2 = GAME_VAR(uint32_t, Cursor_Player);
        if (iVar3 == 0) {
            return 0;
        }
        iVar3 = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
        iVar4 = CALL(Target_TailorOfTheFickle, param_1,
                           ((uint32_t)(uint8_t)GAME_VAR(uint32_t, Cursor_Player)) |
                           ((iVar3 & 0xffu) << 8));
        break;

    case 2:
        iVar3 = 0;
        uStack_104 = 0;
        do {
            outer = (uint8_t)uStack_104;
            uVar6 = 0;
            do {
                iVar4 = CALL(sub_595690, param_1, param_2,
                                   ((uVar6 & 0xffu) << 8) | outer);
                if (iVar4 != 0) {
                    iVar3 = iVar3 + 1;
                }
                uVar6 = uVar6 + 1;
            } while ((int32_t)uVar6 < 5);
            uStack_104 = uStack_104 + 1;
        } while ((int32_t)uStack_104 < 2);

        if (iVar3 == 0) {
            return 1;
        }

        if ((((GAME_VAR(uint32_t, Duel_Seats) >> 1) & 3) >> (*(uint8_t *)(param_1 + 2) & 1) & 1) != 0) {
            uStack_104 = CALL(Effect_GetTarget, param_1, 0);
            uStack_104 = uStack_104 & 0xffu;
            ret2 = CALL(Effect_GetTarget, param_1, 0);
            CALL(Place_AttachedTo, uStack_104, (uint8_t)(ret2 >> 8));
            iVar3 = 0;
            do {
                uStack_104 = uStack_104 ^ 1u;
                uVar6 = 0;
                do {
                    iVar4 = CALL(sub_595690, param_1, param_2,
                                       ((uVar6 & 0xffu) << 8) | uStack_104);
                    if (iVar4 != 0) {
                        CALL(Effect_AddTarget, param_1, uStack_104, uVar6);
                        return 1;
                    }
                    uVar6 = uVar6 + 1;
                } while ((int32_t)uVar6 < 5);
                iVar3 = iVar3 + 1;
            } while (iVar3 < 2);
            return 1;
        }

        r = CALL(Effect_GetTarget, param_1, 0);
        idx1 = (r >> 8) & 0xffu;
        idx2 = r & 1u;
        addr = Place_Card + idx1 * 0x90u + idx2 * 0xd44u;
        val = *(uint16_t *)addr;
        uVar2 = CALL(Card_Name, (uint32_t)(val & 0xfffu));
        buf = (uint8_t *)guest_frame() + 0x14;
        CALL(Format_ExpandString, buf, 0x8c, uVar2);
        CALL(Dialog_SetText, buf);
        goto LAB_inc;

    case 3:
        CALL(Hint_WrongTarget);
        iVar3 = CALL(Pick_ClickedOn, 0xe000e0);
        uVar2 = GAME_VAR(uint32_t, Cursor_Player);
        if (iVar3 == 0) {
            return 0;
        }
        iVar3 = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
        iVar4 = CALL(sub_595690, param_1, param_2,
                           ((uint32_t)(uint8_t)GAME_VAR(uint32_t, Cursor_Player)) |
                           ((iVar3 & 0xffu) << 8));
        break;

    default:
        return 1;
    }

    if (iVar4 == 0) {
        return 0;
    }
    iVar3 = CALL(sub_592b00, param_1, uVar2, iVar3);
    if (iVar3 == 0) {
        return 0;
    }

LAB_inc:
    g = GAME_VAR(uint32_t, Ask_TargetStep);
    b = (uint8_t)g;
    diff = (uint8_t)((uint8_t)(b + 1) ^ b);
    GAME_VAR(uint32_t, Ask_TargetStep) = g ^ (uint32_t)diff;
    return 0;
}
