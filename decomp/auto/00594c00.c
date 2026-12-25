#include "../decomp.h"

/* Handles per-object phase/state transitions driven by a global phase counter. */
static void inc_phase_5c8e(void) {
    uint32_t v = GAME_VAR(uint32_t, Ask_TargetStep);
    GAME_VAR(uint32_t, Ask_TargetStep) = (v & 0xffffff00u) | ((v + 1u) & 0xffu);
}

static void dec_phase_5c8e(void) {
    uint32_t v = GAME_VAR(uint32_t, Ask_TargetStep);
    GAME_VAR(uint32_t, Ask_TargetStep) = (v & 0xffffff00u) | ((v - 1u) & 0xffu);
}

GAME_FN(0x594c00, CDECLCALL, uint32_t, Ask_TwoProngedAttack, (uint8_t *param_1)) {
    uint32_t b = GAME_VAR(uint8_t, Duel_Seats);
    uint32_t sel = (((b >> 1) & 3u) >> (FIELD(uint16_t, param_1, 2) & 1u));

    if ((sel & 1u) == 0) {
        uint32_t idx = GAME_VAR(uint32_t, Ask_TargetStep) & 0xffu;
        switch (idx) {
        case 0:
            CALL(Dialog_SetText, 0x82);
            FIELD(uint16_t, param_1, 4) &= 0x1fff;
            inc_phase_5c8e();
            return 0;
        case 1:
            if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) != 0) {
                dec_phase_5c8e();
                return 0;
            }
            CALL(Hint_WrongTarget);
            if (CALL(Pick_ClickedOn, 0xf0) == 0) return 0;
            {
                uint32_t uVar1 = GAME_VAR(uint32_t, Cursor_Player);
                uint32_t iv2 = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
                if (CALL(Effect_IsTarget, (uint32_t)param_1, uVar1, iv2) == 0) return 0;
                if (CALL(Ask_ConfirmTarget, (uint32_t)param_1, uVar1, iv2) == 0) return 0;
            }
            inc_phase_5c8e();
            return 0;
        case 2:
            CALL(Dialog_SetText, 0x83);
            inc_phase_5c8e();
            return 0;
        case 3:
            if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) != 0) {
                dec_phase_5c8e();
                return 0;
            }
            CALL(Hint_WrongTarget);
            if (CALL(Pick_ClickedOn, 0xf0) == 0) return 0;
            {
                uint32_t uVar1 = GAME_VAR(uint32_t, Cursor_Player);
                uint32_t iv2 = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
                uint32_t r = CALL(Effect_GetTarget, (uint32_t)param_1, 0);
                uint32_t expected = ((iv2 & 0xffu) << 8) | (uVar1 & 0xffu);
                if (r == expected) return 0;
                if (CALL(Effect_IsTarget, (uint32_t)param_1, uVar1, iv2) == 0) return 0;
                if (CALL(Ask_ConfirmTarget, (uint32_t)param_1, uVar1, iv2) == 0) return 0;
            }
            inc_phase_5c8e();
            return 0;
        case 4:
            CALL(Dialog_SetText, 0x84);
            inc_phase_5c8e();
            return 0;
        case 5:
            if ((GAME_VAR(uint32_t, Input_Pressed) & 0x102u) == 0) {
                CALL(Hint_WrongTarget);
                if (CALL(Pick_ClickedOn, 0xf00000) != 0) {
                    uint32_t uVar1 = GAME_VAR(uint32_t, Cursor_Player);
                    uint32_t iv2 = GAME_VAR(uint32_t, Cursor_Index) + GAME_VAR(uint32_t, Cursor_Place);
                    if (CALL(Effect_IsTarget, (uint32_t)param_1, uVar1, iv2) != 0) {
                        if (CALL(Ask_ConfirmTarget, (uint32_t)param_1, uVar1, iv2) != 0) return 1;
                    }
                }
                return 0;
            }
            dec_phase_5c8e();
            return 0;
        default:
            return 1;
        }
    }

    FIELD(uint16_t, param_1, 4) &= 0x1fff;

    int32_t r = (int32_t)CALL(Cpu_PickTarget, (uint32_t)param_1,
                                    FIELD(uint16_t, param_1, 2) & 1u,
                                    (uint32_t)-1, (uint32_t)-1, (uint32_t)-1);
    if (r < 0) return 1;
    if (CALL(Ask_ConfirmTarget, (uint32_t)param_1,
                   FIELD(uint16_t, param_1, 2) & 1u, (uint32_t)r) == 0) return 1;

    r = (int32_t)CALL(Cpu_PickTarget, (uint32_t)param_1,
                            FIELD(uint16_t, param_1, 2) & 1u,
                            (uint32_t)-1, (uint32_t)-1, (uint32_t)r);
    if (r < 0) return 1;
    if (CALL(Ask_ConfirmTarget, (uint32_t)param_1,
                   FIELD(uint16_t, param_1, 2) & 1u, (uint32_t)r) == 0) return 1;

    r = (int32_t)CALL(Cpu_PickTarget, (uint32_t)param_1,
                            1u - (FIELD(uint16_t, param_1, 2) & 1u),
                            1u, 0u, (uint32_t)-1);
    if (r < 0) return 1;
    CALL(Ask_ConfirmTarget, (uint32_t)param_1,
               1u - (FIELD(uint16_t, param_1, 2) & 1u), (uint32_t)r);
    return 1;
}
